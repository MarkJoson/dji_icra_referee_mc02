# MC02 升级/装载链（证据汇总，2026-12-01）

本文件把两条“loader”链分开记录：**应用级装载器 `rm_deamon`**（rootfs，真正解析/解密/校验/安装 MC02 应用包）和 **U-Boot 引导/恢复**（mtd0）。结论均给出 VA/文件偏移；未证实处标“推断”。

## 1. 角色划分（确认）

- `rm_deamon` 是 `wifiapp` 的 loader/supervisor：启动时读 `loader_param`、校验 `appmd5`、拉起 `wifiapp`，并在应用停止时通过 UART/USB/域套接字接收升级包（`app/analysis/loader/README.md`）。
- U-Boot **不处理 `.encx`**：`do_bootm` 只认两种镜像头（`0x27051956` 标准 uImage、`0x01000000` DJI/OpenWrt 头），校验头/数据 CRC、LZMA 解压内核后 `bootargs` 启动；TFTP 升级只是整段擦写 `firmware` 分区（VA：`80010c98`、`800227d0`、`80xxxxx` TFTP 命令）。`.encx` 的 AES 密钥/解析只在 `rm_deamon` 中出现（U-Boot 全串搜索无 `encx/aes/md5`，见 `env/analysis/uboot/README.md`）。
- 因此升级时的信任边界在 `rm_deamon`：它接受 `192.168.1.2`（PC/RMTool）经 UDP 60000 或 `ttyGS0`/`ttyATH0` 发来的帧，解密、校验、执行包内 `update.sh`。

## 2. `rm_deamon` 升级流水线（确认，VA 均属 0x400000 基址）

1. **接收帧**：14 字节 `0x5A` 头（CRC8 poly `0x8C/0x77`）+ 载荷 + CRC16 poly `0x8408/0x1862`；解析器 `FUN_004016a8`，分发 `FUN_00401900`。命令表由 `FUN_00406334` 注册：
   - `0x80` `FUN_004057b0`：版本/能力查询，回 `0x80`（version、MAC 令牌）
   - `0x81` `FUN_00405880`：MAC 令牌握手，回 `0x81`
   - `0x82` `FUN_00405a80`：载荷 `0x110`＝小端 seq(u32)@`+0xe` + 0x100 字节数据@`+0x12` + 12 字节 ID；seq×0x100 即明文偏移，重复块只 ACK；进度回 `0x82`
   - `0x83` `FUN_00405974`：提交/校验（payload：verify_type=1 + md5[16] + ID12），回 `0x83`
   - `0x85` `FUN_00405908`：读硬件码会话，回 `0x85`（hw_code `0x00010001`）
   - `0x86` `FUN_00405c6c`：开始会话，payload＝**84 B `IMAGE_HEADER` + ID12**；设备按大端 dword 解码进候选记录 `0x41b4e0`（image_type@`+0x10`、写目标/文件 id@`+0x14`、size@`+0x18`、security_information@`+0x20`、明文摘要@`+0x30`），校验硬件码与地址一致性
   - `0x8f` `FUN_00407a11`：退出应用、回到 bootloader 阶段
   - 状态上报 `0x1502`（`FUN_004069b8`，`upgrade : %d`）
2. **落盘与解密**：`0x82` 目标由 `image_write_addr` 决定（`0` → `/tmp/tmp_bin`；`0x80000000+x` → `/etc/robomaster/config/app_param` 偏移 x）。`security_information == 1` 时对 0x100 字节块原地调用 `FUN_0040493c`（**AES-128-CBC 解密，首块零 IV，链在本块内延续，每 0x82 重置**；key `91709ad326672ac382b66927e6d88421` @VA `0x40a024`，S 盒 @`0x408db8`）。落盘 `fopen(...,"a+")`，实际始终追加到 EOF（seq 只用于去重/末块裁剪/进度）。
3. **包切分**：`0x83` 收到最后块后 `FUN_00407fb0`：
   - `FUN_00407718`：`dd if=/tmp/tmp_bin bs=1 count=<len> of=/tmp/md5_bin` + `md5sum`
   - `FUN_00407a4c` → `FUN_00407aa0`：解析已解密 `tmp_bin` 的 12 字节内层头（magic 对比 `DAT_00407c48`＝`0x899a1bcd`，version，总长），再读 5×u32 段长，按段写 `/tmp/fileN.bin`
   - `chmod("/tmp/file1.bin", 0777)` 并 `system("/tmp/file1.bin")`（即 `update.sh`）
4. **提交判定**：计算解密后应用段（`tmp_bin` 前 `image_size` 字节）的 MD5，与 `0x86` 头里的明文摘要（候选记录 `+0x30`，帧 payload `+0x3e`）比较；相同且 `image_type==0` 才把摘要/版本/startup/param 写活动记录并持久化 `loader_param`，状态 `6`、进度 `0xff`；随后 `bootloader_destory` → 取消串口/运行线程、`killall -q wifiapp`，转监控线程并重拉应用。摘要不符 → 状态 `5`、status `3`（此时脚本已执行过）。
5. **持久化**：`update.sh` 安装 `/tmp/file2.bin`→`/usr/bin/wifiapp`、`/tmp/file3.bin`→`module_state_errno.csv`，并把新 md5 写 `/etc/robomaster/config/appmd5`；`loader_param` 40 B 记录由 loader 在成功后重写（layout：loader/app version、module type/sub、app_status、app_size、app_startup、app_param_start、md5 @`+0x18`）。`image_write_addr=0x80000000` 的类型可在不重写应用的情况下只更新 `app_param`（12 B）。

## 3. 启动闸门（确认）

- `loader_param_init`（VA `0x407e90`）预填 `0xFFFFFFFF`，读 `loader_param`（40 B）；`app_param` 可选（12 B 覆盖 `+0x14..0x1f`）。
- 运行线程 `0x4083d0` 在 `update_state==1` 时调用 `FUN_00407930`：`cat appmd5` 与 `md5sum /usr/bin/wifiapp` 取 32 字符比较。匹配才允许启动；否则 loader 停在接收状态等待升级。
- 启动后 `monitor_checkapp`（`0x4082f0`）用 `ps|grep` 检查 `wifiapp`，缺失即 `system("wifiapp &")`。

## 4. 外层 `.encx` 与内层包

- PC/RMTool 把 `.encx` 外层 84 B `IMAGE_HEADER` 里的同一 84 B 结构**原样作为 0x86 帧载荷**发给设备（字段 LE，含摘要），设备据此建立会话；随后 0x82 发送的是去掉外层头的 AES-CBC 密文，解密后的 tmp_bin 以 32 B 内层头（magic `0x899a1bcd`）开始，后接脚本/ELF/CSV。内层头字段：magic `0x899a1bcd`、version `1`、`body_len`、`script_len`、`elf_len`、`csv_len`、保留。
- 同一 AES key 已由 `firmware_apps/tools/decrypt_encx.py` 证明可逆；`firmware_apps/tools/pack_encx.py` 原样重打包与原包 SHA-256 一致。

## 5. U-Boot 侧（引导/恢复，确认）

- `bootcmd=bootm 0x9F030000`（kernel 分区 +0x200）；`do_bootm`（VA `80010c98`）读 `0x01000000` DJI 头：`+0x74` load=`0x80060000`、`+0x78` entry、`+0x7c` whole size、`+0x80` kernel off=`0x200`、`+0x84` kernel size、`+0x88` rootfs off、`+0x8c` rootfs size、`+0x98..0x9c` 版本；头 CRC 仅对标准 uImage 校验（DJI 头打印 `skipped`），数据校验受 `verify_data` env 控制；压缩固定 LZMA（`FUN_800227d0`，props/8 字节 size）。
- 无按键时 `main_loop`（`FUN_8001c734`）直接 `run bootcmd`；按键（低有效，GPIO 由 `FUN_800206a0` 读取）→ 打印 `Recovery...` → `run recovery`（缺失则打印 `recovery script is missing in env!`）；`recovery` 脚本 3 s 进控制台、10 s 上限。`stop_boot` 阻止后续正常启动。
- TFTP：`fw_upg`/`uboot_upg` 脚本在 env 内，但 U-Boot 映像**没有网络栈/`ping`/`tftpb` 命令**（命令表 36 条无网络项），故这两个脚本在实机上不可用 [确认]；实际升级靠内核里的 rm_deamon，U-Boot 只在 `erase/cp.b` 存在时整段写 firmware。
- U-Boot 版本串 `U-Boot 1.1.4-5e61c857-clean`、自定义命令 `version/button/ledon/ledoff/rstbywdt/setclk/gpio`。

## 6. 安全性质小结

- 机密性：AES-128-CBC + 硬编码 key/零 IV（同一 key 可解所有 `.encx`）；U-Boot 明文。
- 完整性：帧 CRC8/CRC16 防传输错误；安装前 MD5（记录内 md5 + `appmd5`）防损坏/替换，**无签名**。
- 回滚：无防降级；`loader_param`/`appmd5` 与文件同区，旧包可直接刷。
- 恢复：U-Boot 按键 recovery + TFTP；loader 校验失败会停在升级模式而不是启动坏应用。
