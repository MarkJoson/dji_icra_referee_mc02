# MC02 全栈逆向与仿真总结（2026-12-01）

设备：RoboMaster MC02（DJI `DJI-RM-WIFI-v2`，Atheros AR9342 rev3 / MIPS 74Kc，Linux 3.10.49，OpenWrt r48549）。
全部结论来自只读设备全片 dump（`env/firmware/device_flash/20261201-041652/`）及解压产物；细节见各分报告。

## 交付物

| 主题 | 报告 | 关键产物 |
|---|---|---|
| 用户态 loader / 升级 | `app/analysis/loader/README.md` | `app/analysis/loader/excerpts/`、`tools/run_upgrade_harness.sh`、`tools/feed_upgrade.py`；golden 二进制全链路实测通过 |
| 内核私有驱动 | `env/analysis/kernel/README.md` | `ghidra_out/`、`excerpts/`；OLED/ATSHA/IR/art 完整 ABI 与桩契约 |
| 内核本体/板级 | `env/analysis/kernel/vmlinux_notes.md` | 机器表、ART/WMAC、USB 角色、看门狗、模拟器需求；`vmlinux_out/` 9059 函数 |
| U-Boot | `env/analysis/uboot/README.md` | boot stub/指令级分析、命令表、env、恢复流程、仿真需求 |
| 用户态仿真 | `env/qemu/user/README.md`（子代理产物） | `env/qemu/user/qemu_full.sh`、`env/qemu/user/tools/make_full_rootfs.sh`、`env/qemu/user/stub/rm_supervisor.c`、`env/qemu/user/fixtures/net_up.py` 等 |
| 全系统仿真 | `env/qemu/system/FRONTIER.md` | 本地 qemu-system 安装、stock 机器结论、QEMU 8.2.2 `hw/mips/ar9342.c` 机器 + 补丁；已编译并跑到内核内存映射/延迟校准 |

## 1. 引导链（U-Boot，mtd0）

- mtd0 前 `0x303c` 字节为 XIP boot stub：异常向量 → CP0/DDR/GPIO 初始化 → RAM 探测 → 自搬运 → 校验 uImage magic（仅 magic）→ LZMA 解压到 `0x80010000` → 跳转。U-Boot 再自搬运到 RAM 顶端。
- U-Boot 命令表 36 条，含 `bootm/erase/cp.b/setenv/saveenv/button/ledon/ledoff/rstbywdt/setclk/gpio/version`；**无网络命令**，env 的 `fw_upg/uboot_upg`（TFTP）在实机不可用。
- 正常启动 `bootcmd=bootm 0x9F030000`，kernel 分区 +0x200；DJI 头（magic `0x01000000`）字段 load/entry `0x80060000`、数据偏移 `0x200`、LZMA 长度 `0x10fe00`；头/数据 CRC 均不校验（`verify_data` 默认关）。
- 恢复：GPIO14 低有效按键，3–9 s 进无口令 `u-boot>` 控制台，10 s 上限；`stop_boot` 阻止继续启动。MAC 取自 mtd0 `0x1fc00`（非法则默认 `00:03:7F:09:0B:AD`），不读 ART。
- U-Boot 无任何 AES/SHA/MD5/签名；“AEs1”只是压缩流普通字节。

## 2. 应用级 loader `rm_deamon` 与升级（核心）

- `rm_deamon` 由 `rm_init.sh` 在 `host_mode=0` 时启动；读 `loader_param`/`app_param`，在 `update_state==1` 时用 `appmd5` 对 `/usr/bin/wifiapp` 做 MD5 闸门，通过后转监控并以 `system("wifiapp &")` 拉起应用；失败则停在 bootloader 模式等待升级。
- 升级帧：14 B `0x5A` 头 + CRC8（0x8C/0x77）+ 载荷 + CRC16（0x8408/0x1862），命令 `0x80/0x81/0x82/0x83/0x85/0x86/0x8f`，状态 `0x1502` 强制走 UART；UDP 60000、`ttyGS0`、`ttyATH0`、域套接字均可承载。
- `0x86` 携带 84 B 小端 `IMAGE_HEADER`（image_type、写目标、size、security_information、明文 MD5@+0x30），先校验硬件码与地址区间并删目标文件；`0x82` 发 `seq(u32 LE)+0x100 加密块`，`security_information==1` 时以固定 key `91709ad326672ac382b66927e6d88421`、零 IV 做 AES-128-CBC（每块重置）原地解密；写用 `fopen("a+")` **追加**。
- `0x83` 先 `dd`+`md5sum`，再拆 `0x899a1bcd` 内层包（脚本/ELF/CSV）并 `chmod 0777` + `system("/tmp/file1.bin")`——**脚本先执行，随后才比对 MD5**；不匹配状态 3 但脚本已运行。
- 成功：写回摘要/版本并持久化 `loader_param`，杀 `wifiapp` 重启；`appmd5` 闸门再次生效。全程无签名、无防降级，key 硬编码。
- RMTool 侧结构/命令顺序与反编译一致（`0x80/0x81/0x82/0x83/0x85/0x86` 分别 128/129/130/131/133/134）。

## 3. 内核与驱动

- vmlinux 实基址 `0x80060000`（入口 `0x80061000`，前 4 KiB NOP 雪橇）；镜像内 CMDLINE 块 `0x80060408` 由 `__image_cmdline` 注入。
- 机器表插入 DJI 项 type `0x75`（`0x8035e484`），setup `dji_rm_wifiv2_setup` `0x8033201c`：env `macaddr=` 覆盖 MAC、注册 m25p80（cmdlinepart）、按 strap 选 USB 角色、WMAC 校准取自 ART+0x1000（`0xbfff1000`），不注册 eth/LED/按键；打印 `@@ del eth0`。
- 强制 `mtdparts=spi0.0:...` 与 `root=/dev/mtdblock3`；rootfs 自动 root、firmware 拆分；内建 `ath79_wdt`（15 s，magic `'V'` 关 nowayout，复位 bit24）。
- 私有模块：`rm_debugfs`（debugfs `host_mode`=strap bit7 反相）、`rm_oled`（260:1，1024 B 列-页帧、ioctl 6b00–6b03）、`rm_atsha204a`（261:1，GPIO 位操作 + CryptoAuth 包，wake `04 11 33 43`、成功 `04 00 03 40`）、`rm_ir`（98:0，NEC 解码、8 B 记录）、`g_serial`（被改为 VID 0xFFF0/PID 0x0008/产品串）、`/art/art.ko`+`nart.out`（DK/校准）。
- `ci_hdrc.ko` 被改为纯 gadget（无条件打印 `doesn't support host`）。

## 4. 用户态 QEMU 仿真

- `env/qemu/user/qemu_full.sh`：`unshare -r -m -p --fork` 私有 PID/mount 命名空间 + chroot 真实 rootfs；seccomp USER_NOTIF 监督器（`rm_supervisor.c`）伪造 rm 设备、debugfs/gpio 属性、wlan0 ioctl、把 `192.168.1.2` 重写回环；真实 PTY 串口、IR FIFO、OLED PPM、ATSHA 有状态响应器。
- 已验证（`bash env/qemu/user/qemu_full.sh --timeout 45` → RESULT: PASS，20 PASS / 0 FAIL / 3 WARN）：appmd5 闸门通过、bootloader 销毁、监控拉起 `wifiapp`（16 线程）、域套接字、UDP 60000/60001 bind、0x80/0x140f 回包、串口 0x80 交互、IR 注入读取、OLED 帧/PPM、OLED ioctl、ATSHA 命令/校验（MAC/CheckMAC/Verify）。WARN 仅为未跑升级会话（无 0x1502）与无会话的 0x82 包。
- 真机 `wifiapp` 的协议收发由 `WIFI_GetCurConnSsidType()`（`*(u32*)0x48a054`）门控；rootfs 内放置假 `iwinfo`（Link 7/70、SSID RM-STU）并提供 `net_up.py` 兜底置位，使收发可用。
- 已知限速：qemu-user 无 slirp，固定回包目的地址靠二进制补丁 `192.168.1.2→127.0.0.1`；wpa/nl80211 仍失败（假 iwinfo 绕过）；`ps` 需私有 PID 命名空间。

## 5. 全系统 QEMU

- stock `malta/mipssim` 均无法启动真实内核/U-Boot（SoC 探测 0 或 TLB/总线异常）。
- 已产出 `hw/mips/ar9342.c` 骨架 + QEMU 8.2.2 补丁并编译成功（`-M ar9342` 注册）；当前能引导真实内核到控制台、SoC/机器表（`MIPS: machine is DJI RM-WIFI v2`）、env 扫描、16 MiB flash 映射与 mtdblock 出现；最新阻塞为 SPI 分区/`mtdblock3` 未建立导致 root 挂载 panic（`ath79-spi` 早期 -22，仍在迭代）。SoC ID 仍返回 `0x0130`（打印 QCA9556，应改 `0x0120`）。
- 达成真实 rootfs 用户态估计 2–4 人周（P0/P1 后主要风险 SPI NOR、ChipIdea UDC、WMAC、KSEG2/TLB）。

## 6. 证据入口

- 帧/命令/结构：`app/analysis/loader/README.md` §4–§5；升级实测 `app/analysis/loader/tools/`。
- 驱动 ioctl/桩契约：`env/analysis/kernel/README.md` §0/§9 及各模块节。
- 板级/内存/模拟器需求：`env/analysis/kernel/vmlinux_notes.md` §2/§11；U-Boot：`env/analysis/uboot/README.md` §7。
- 全片/分区哈希与 env：`env/firmware/device_flash/20261201-041652/MANIFEST.txt`、`metadata.txt`。

## 7. 未决

- `loader_param` 的 `app_size`（0x14815）与 `appmd5` 文件不一致的语义；`0x81` status 7/session 字节边界；type-2 地址窗口。
- 实机 LED sysfs 节点缺失（DJI setup 不注册，脚本可能空跑）；RAM 实际容量。
- 全系统机器 P0/P1 之后的设备模型。
