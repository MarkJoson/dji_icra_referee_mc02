# rm_deamon（MC02 用户态启动器/升级守护进程）逆向报告

- 样本：`env/firmware/rootfs_dump/20261130-175320/usr/bin/rm_deamon`
- 类型：ELF32 MSB MIPS32r2（microMIPS/MIPS16e 指令流，`cpIC`/compact、`noreorder`），uClibc 动态链接
- 基址 `0x400000`，入口 `0x4013a0`，`.text` 文件 `0x0..0x9f14`，`.data` VA `0x41a000`，BSS 至 `0x41b82c`
- 大小 41,480 B，md5 `2d5314a7a90170b576a9f956970a1e3c`
- 启动方式（rootfs 内）：`/etc/robomaster/bin/rm_init.sh:89` 在 `HOST_MODE=0`（USB device 模式）下执行 `rm_deamon &`；host 模式不启动它
- 文中 **确认**=指令/字符串/符号直接可证；**推断**=由上下文得出

> 运行时验证：报告中的升级/追加写/解密/落盘/执行脚本行为已用 qemu-binfmt + bwrap 沙箱（`app/analysis/loader/tools/run_upgrade_harness.sh`、`feed_upgrade.py`）对 golden 二进制实测：0x86→0x82×N→0x83 全链路返回成功，`/tmp/tmp_bin` 逐字节等于明文、md5 匹配，`/tmp/file1.bin` 被 chmod+执行并留下 marker。两段式（>256 B）实测证明落盘为**追加**，地址序列仅用于去重/进度/末块裁剪。

---

## 1. 启动流程（`main` 0x401340 / `entry` 0x4013a0）

`entry` 直接调 `__uClibc_main(main, …)`；`main` 无参数、**不做 daemon 化**（无 fork/setsid/chdir/stdio 重定向），继承 rm_init 的工作目录与 stdio。

`main` 顺序（全部为确认调用）：

| # | 地址 | 调用 | 作用 |
|---|---|---|---|
| 0 | 0x401340 | — | 函数体开始 |
| 1 | 0x401342 | `FUN_00407e90` | `user_init`：打印 `user_init`、读 wlan0 MAC（失败保持 12×0xff）、预置并读 `/etc/robomaster/config/loader_param`（10×u32=40 B）并逐字段打印、预置并读 `/etc/robomaster/config/app_param`（3×u32=12 B），把 app_param 缓冲区地址（0x41b7e8）写入 loader_param 运行时结构 +0x14 |
| 2 | 0x401348 | `FUN_0040646c` | loader_param 合法性检查/迁移：校验 magic `0x0500000a`；非法则重建并落盘（0x4064a4-0x4064d0）；合法时尝试从 +0x14 指向处复制 12 B app_param 到 0x41b698（见 §3，实际条件恒假） |
| 3 | 0x40134e | `FUN_00401b0c` | 协议核心：注册 TX 汇聚回调 `0x406960`（0x401540）与 RX 入环回调 `0x401af0`（0x406998），初始化 4 个 RX 环形缓冲（0x401648，各 0x200 B），清空 10 项命令分发表（0x401978） |
| 4 | 0x401354 | `FUN_004065e4` | 事件表 0x41b540 清零 + 递归互斥 0x41b6e4 + 注册 10 ms 软定时回调 `0x4065a0`（经 `FUN_0040683c` 写 0x41b574） |
| 5 | 0x40135a | `FUN_00406334` | 初始化状态互斥 0x41b680；注册事件 id（`0x41b4d0`，初值 100）；`*0x41b4d4=0`；`FUN_00404910` 用内置 key 生成 AES-128 轮密钥到 0x41b420；注册命令 0x80/0x85/0x86/0x81/0x82/0x83（0x406360-0x4063b4，表 0x41b3c4） |
| 6 | 0x401360 | `FUN_00406940` | 创建软定时线程（`FUN_0040679c`，栈 0x100000）后**进入 `FUN_004085f0` 管理者主循环**（正常永不返回） |
| 7 | 0x401366-0x401392 | 死代码 | 仅当 `FUN_004085f0` 在 `wifiMsgInit` 失败时返回才会执行：取事件、循环 `FUN_004016a8`（解析）/`FUN_00406230`（app md5 复核）/`FUN_00406708`（事件轮询） |

`FUN_004085f0`（0x4085f0）确认动作：

1. `signal(1/2/3, 0x4085a9)`（`0x408874` 指针）；SIGTERM(15)/SIGCHLD 未注册。
2. `sem_init(0x41b81c, 0, 1)`；失败 `exit(1)`（0x40872x）。
3. 注册命令 0x8f（`FUN_00407a38`→0x407a11）。
4. `FUN_00406f00`：`open("/dev/ttyATH0", O_RDWR|O_NOCTTY)`、`FUN_00406a30(fd,2000000,8,'N',1)`；`open("/dev/ttyGS0")` 同参数（0x406f00-0x406f9a，波特常量 0x1e8480）；最后 `FUN_00407188` 建 WiFi UDP 套接字。
5. `FUN_00407ce4`：建两个 AF_UNIX 数据报套接字，server 绑 `/tmp/rm_deamon.server`（fd→0x41a0b4），client 地址 `/tmp/rm_deamon.client`（fd→0x41a0b0）。
6. 依次创建线程 `rmdeamon_unpack_thread`(0x408469)、`bootloader_com_port_thread`(0x408389)、`bootloader_runapp_thread`(0x4083d1)，栈/可 join。
7. 管理者状态机（0x408680-0x408888）：
   - 初值 `.data`：0x41a0d0=1（update_state=app）、0x41a0d4=1（bootloader 阶段）、0x41a0d8=1（check 禁止）。
   - `sem_wait` 后在 `update_state==1 && monitor_flag!=1` 时：销毁 monitor、`system("killall -q wifiapp")`、重开串口/WiFi、重建 bootloader 线程；在 `check_flag==0 && monitor_flag!=0` 时：销毁 bootloader 线程、关闭串口/WiFi、创建 `monitor_ipc_thread`(0x40828d) 与 `monitor_checkapp_thread`(0x4082f1)。

信号 `SIGINT/SIGQUIT/SIGHUP` → `0x4085a9` → `FUN_004084b4`：取消/join 三线程、关串口、关/清 IPC、`sem_destroy`、打印 `AllCleanup!`、`exit(0)`（0x4085aa）。

无 mkdir、无文件创建于启动阶段；loader_param 非法时由第 2 步 `rm`+重写。

---

## 2. 全局数据布局（BSS/.data）

| 地址 | 大小 | 含义 |
|---|---|---|
| 0x41a024 | 16 | AES-128 key `91 70 9a d3 26 67 2a c3 82 b6 69 27 e6 d8 84 21`（文件 0xa024） |
| 0x41a090 | 12 | fd 表：+0 ttyATH0，+4 ttyGS0，+8 UDP 套接字 |
| 0x41a0b0 | 8 | IPC：+0 client fd，+4 server fd |
| 0x41a0c0 | 1 | update.sh 返回值 |
| 0x41a0d0 | 4 | update_state（1=app 模式，0=loader/升级模式）。初值 1 |
| 0x41a0d4 | 4 | monitor/bootloader 阶段标记。初值 1 |
| 0x41a0d8 | 4 | check 禁止标记。初值 1 |
| 0x41a20c | 1 | 当前帧来源端口：0=UART，1=WiFi，2=IPC，3=USB；TX 路由读它 |
| 0x41a2b4 | 4×0x30 | RX 环形缓冲结构（buf/end/size/used/read/write/互斥） |
| 0x41a374 | 4×0x200 | 环形数据区 |
| 0x41ab74 | 4×0x210 | 帧解析状态机 + 0x200 组帧缓冲（+0 环指针，+4 帧指针=+0xa，+8 长度，+0xa 缓冲，+0x20a 状态，+0x20c 计数，+0x20e 端口） |
| 0x41b3b4 | 4 | TX 汇聚回调=0x406961 |
| 0x41b3c0 | 4 | 分发表“已进入”标记 |
| 0x41b3c4 | 10×8 | 命令分发表：`{u16 key, u32 handler}`，键 0x80..0x8f |
| 0x41b4d0 | 2 | 升级事件 id |
| 0x41b4d4 | 0x54+ | 升级状态/请求镜像（见 §4/§5） |
| 0x41b540 | 5×8 | 事件表：`{u16 id, u32 倒计时}` |
| 0x41b570 | 4 | 软定时线程句柄 |
| 0x41b574 | 4 | 10 ms 事件倒计时回调 |
| 0x41b580/84/88/5c0 | 4 | RX 入环回调（WiFi/USB/UART/IPC 共用 0x401af0） |
| 0x41b590 | 0x10 | UDP 目的 sockaddr：192.168.1.2:62101（0xf295） |
| 0x41b5a0 | 0x10 | UDP 本地 bind sockaddr：0.0.0.0:60000 |
| 0x41b5b0 | 0x10 | 备用 sockaddr：192.168.1.2:62222（0xf30e） |
| 0x41b650 | 4 | 提交计数（首个 0x83 置 1，updater 门控） |
| 0x41b680 | 互斥 | 状态/持久化锁 |
| 0x41b698 | 0x24 | app_param 副本（+8 期望 module id，实际恒 0） |
| 0x41b6bc | 0x28 | **活动 app 记录**（loader_param 同构） |
| 0x41b76c / 0x41b6fc | 0x6e | IPC server/client sockaddr_un |
| 0x41b7dc | 12 | 本机 ID（MAC 失败填 12×0xff，用于帧校验/回显） |
| 0x41b7e8 | 12 | app_param 运行缓冲 |
| 0x41b7f4 | 40 | loader_param 运行缓冲（见 §3） |
| 0x41b81c | 1 | 管理者信号量 |

---

## 3. 配置格式

### 3.1 `/etc/robomaster/config/loader_param`（40 B，10×u32）

设备样本（`xxd`）：

```
05 00 00 0a  07 00 00 12  01 00 00 ff  00 01 48 15
00 00 00 00  80 00 00 00  5d 4b 54 d6  fb b2 e4 36
de ff 63 4d  31 b8 2f af
```

| 偏移 | 类型 | 含义 | 样本 |
|---|---|---|---|
| 0x00 | u32 | magic `0x0500000a` | 0x0500000a |
| 0x04 | u32 | app_version（点分四字节） | 7.0.0.18 |
| 0x08 | u8 | module_type | 1 |
| 0x09 | u8 | module_sub_type | 0 |
| 0x0a | u8 | app_status（0 正常） | 0 |
| 0x0b | u8 | 填充/0xff | 0xff |
| 0x0c | u32 | app_size | 0x14815 |
| 0x10 | u32 | app_startup_address | 0 |
| 0x14 | u32 | app_param_start_addr（运行时被覆盖为 app_param 缓冲地址 0x41b7e8） | 0x80000000 |
| 0x18 | 16 B | app_md5（升级时提交的明文摘要；样本值不等于当前 `/etc/.../appmd5`，用途待定） | 5d4b…2faf |

校验/修复（`FUN_0040646c` 0x40646c）：

- magic 不等（0x40649a）→ 重置：+4=-1、magic、+8=1、+0xc/+0x10/+0x14=0、+9=0（0x4064a4-0x4064b2），随后带最多 3 次重试落盘（0x4064d0 循环，`FUN_00406854` 删除、`FUN_004068bc` 写回并读回比较）。
- magic 相等时另有一条 app_param 复制路径：`(int)*(void**)(+0x14)-1 < 0xfffe`（0x40655c-0x406564）成立才 `memcpy(0x41b698, ptr, 12)` 并检查副本 +0 也等于 magic、副本 +8 < 0x10。**运行时 +0x14 已被 `user_init` 写成 0x41b7e8（远大于 0xfffe），该条件恒假**（已知 fixture + qemu dump 证实 0x41b698 未被填充），故正式固件中 app_param 副本实际不生效。推断是“地址范围检查”与“指针覆盖”之间的设计错位。
- 文件 40 B 全部按 `fread(buf,4,10)` 读；写回 `fwrite(buf,4,10)`。
- **版本号不做大小/兼容比较**：loader_version/app_version 仅保存、打印、经 0x80 上报并被 wifiapp 显示；真正的“能不能跑”由 appmd5 决定。app_status 正常为 0，升级中 mode 0 会临时置 1。

### 3.2 `/etc/robomaster/config/app_param`（12 B，3×u32）

`user_init` 直接读 3×u32 到 0x41b7e8；`FUN_0040646c` 只在上述死条件成立时复制到 0x41b698。字段推断：`{u32 magic(0x0500000a), u32 ?, u8 module_id @8, …}`（校验只查 magic 与 `+8<0x10`）。parser 用 0x41b698+8 作为期望 module id（frame[8]&0x1f 必须相等）；由于复制路径不执行，实际期望值恒为 BSS 0。

### 3.3 `appmd5` 与 app 校验

- `/etc/robomaster/config/appmd5` 为 32 字节 ASCII md5 + 换行。
- `FUN_00407930`（0x407930）：`popen("cat /etc/robomaster/config/appmd5")` 读 0x20，`popen("md5sum /usr/bin/wifiapp |awk '{print $1}'")` 读 0x20，`memcmp` 两段（0x4079b2）；不等打印 `md5 check failed!`（0x4095f8）返回 -1。
- 调用者 `bootloader_runapp_thread`（0x4083d0）：仅当 `update_state==1` 时每秒检查；成功且状态未变则 `check_flag=0` + `sem_post`（0x408432）；失败只静默重试 → loader 停留在 bootloader 阶段，串口/USB/WiFi 一直可用，可重新升级。appmd5 与 wifiapp 同时缺失时两侧缓冲均为 0 → 判定“通过”。
- wifiapp 侧 `sysparam_init`（`src/decomp/cluster_08_sysparam.c:91`）读同一 loader_param 前 40 B，取 +0 为 loader 版本、+4 为 app 版本，读失败置 0xffffffff；UI 用 `Loader:x.y.z.w` 显示（cluster_05_ui_pages.c:2312），`0xffffffff` 的模块版本显示 `Module%d: Firmware Damaged`（cluster_05_ui_pages.c:2376）。

---

## 4. 串口/USB/WiFi 帧协议

### 4.1 物理层

| 端口 | 设备/通道 | 配置 | 打开点 |
|---|---|---|---|
| 0 | `/dev/ttyATH0`（USART1，调试/工具 UART） | 2,000,000 8N1，原始模式 | `FUN_00406f00` 0x406f0e |
| 3 | `/dev/ttyGS0`（USB gadget 串口） | 同上 | 0x406f32 |
| 1 | UDP，bind 0.0.0.0:60000，目的 192.168.1.2:62101 | SO_REUSEADDR/SO_BROADCAST，rmem/wmem=3407872，udp_mem 调大 | `FUN_00407188` 0x4071a4/0x407246 |
| 2 | AF_UNIX dgram `/tmp/rm_deamon.server` | — | `FUN_00407ce4` 0x407d3e |

`FUN_00406a30` 波特表（数组 0x409100，speed_t 表 0x4090c0）：3500000/3000000/2500000/2000000/1500000/1152000/1000000/921600/460800/230400/115200/57600/38400/19200/9600/4800；c_cflag 清 CLOCAL 等，8 数据位设 CS8，'N' 无校验，1 停止位，`tcflush(TCIFLUSH)`，`tcsetattr(TCSANOW)`。

`bootloader_com_port_thread`（0x408388）循环 `FUN_00406fdc`：阻塞 `select` 三个 fd，USB 读→回调(port=3)，UART→(0)，WiFi `recvfrom`→(1)，每次 ≤1024 B；IPC 由独立线程 `monitor_ipc_thread` 读，→(2)。

### 4.2 帧格式（14 B 头 + payload + 2 B CRC）

| 偏移 | 字节 | 含义 |
|---|---|---|
| 0 | 1 | 同步 `0x5A` |
| 1-2 | 2 | payload 长度，**LE16**（<0x1f0） |
| 3-4 | 2 | 序号 LE16（发送时自增） |
| 5 | 1 | robot.type（回显） |
| 6 | 1 | robot.id（回显） |
| 7 | 1 | receiver.type；必须为 1 或 0xff，否则帧丢弃 |
| 8 | 1 | receiver.id；高 3 位保留，低 5 位必须等于 0x41b698+8 |
| 9 | 1 | sender.type（RMTool 固定 0x81，回显） |
| 10 | 1 | sender.id；高 3 位保留，低 5 位=本机 module id（0x41b6bc+8） |
| 11-12 | 2 | cmd_id LE16（分发表键） |
| 13 | 1 | CRC8，覆盖 0..12，init 0x77，表 0x408bb0 |
| 14… | n | payload |
| 14+n | 2 | CRC16 LE，覆盖 0..13+n，init 0x1862，反射多项式 0x8408，表 0x4089b0 |

组帧 `FUN_00401560`（0x401560）；解析状态机 `FUN_004016a8`（0x4016a8：0=等 0x5A，1=存首字节，2=拼长度，3=收 14 B 头并验 CRC8，4=收 payload+CRC16）。CRC8/CRC16 与 RMTool `CRCCheck.cs` 表逐字节一致。分派 `FUN_00401900`（0x401900）按帧头 11-12 的键查表 0x41b3c4；命中后以 `(帧指针, 总长)` 调 handler。TX 汇聚 `FUN_00406960` 根据全局 0x41a20c 选 UART/USB/WiFi 写回；**port=2 无写出口**。

注意 RMTool 的 `T_HEADER` 字段序为 robot/receiver/sender；设备把 [9] 当请求 sender 回显到响应 [7]，响应 [9]=1（本模块类型），[10]=本机 module id。

### 4.3 命令表（表 0x41b3c4，注册于 0x406360-0x4063b4 + 0x407a38）

| cmd | handler | 请求 payload | 响应 payload | 语义 |
|---|---|---|---|---|
| 0x80 (128) | 0x4057b1 | 无 | 0x18 | QueryInfo：返回格式/APP 版本（混合字节重排）、loader 版本、module_type<<24、12 B ID |
| 0x81 (129) | 0x405881 | 0x14：len u32 + encrypt u32 + ID12 | 0x0d：status+ID | ReqUpdateStart；查 ID，`state=2`，`FUN_00408118(2)`（update_state=0），事件 500；status=7 当 session 字节为 0，否则 0。len/encrypt 被忽略（真正值来自 0x86） |
| 0x82 (130) | 0x405a81 | 0x110：seq LE32 + 0x100 数据 + ID12 | 0x11：status+addr4+ID12 | UpdateData（§5） |
| 0x83 (131) | 0x405975 | 0x1d：verify_type=1 + md5[16] + ID12 | 0x0d：status+ID12 | UpdateEnd（§5） |
| 0x85 (133) | 0x405909 | 0x0c：ID12 | 0x10：hw_code 0x00010001 + ID12 | QueryHardwareCode；session 字节清 0，事件 500 |
| 0x86 (134) | 0x405c6d | 0x60：84 B IMAGE_HEADER + ID12 | 0x0d：status+ID12 | SendImageHeader/开始会话（§5） |
| 0x8f (143) | 0x407a11 | 无 | 无 | 若 check 禁止为 0：update_state=0、check 禁止=1、`sem_post` → 管理者销毁 monitor、`killall wifiapp`、重开端口、回 bootloader 阶段 |

RMTool 另有 0x87(135) enter-app，本二进制未注册（忽略）。升级进度用独立 cmd=5、键 0x1502、payload 1 字节、强制经 UART 发出（`FUN_004069b8` 0x4069b8 临时把 0x41a20c 置 0）。

超时/重试：设备侧没有自动重发，只把升级事件 0x41b4d0 的 5 s 倒计时在每个相关帧时重置；每数据帧须被 ACK 后才由 RMTool 发下一帧（停等）。0x80 只上报 loader/app 两个版本字与 module_type，**不上报 startup/param 地址**；地址只存在于 loader_param 文件。

---

## 5. 升级流水线与解密

### 5.1 IMAGE_HEADER（0x86 payload，84 B；RMTool `IMAGE_HEADER.cs`，Pack=4，**LE**）

| 偏移 | 类型 | 含义 |
|---|---|---|
| 0x00 | u32 | image_format_version |
| 0x04 | u32 | app_version |
| 0x08 | u32 | app_startup_address |
| 0x0c | u32 | app_param_address |
| 0x10 | u32 | image_type（0/1/2） |
| 0x14 | u32 | image_write_addr（同时作为目标 file id） |
| 0x18 | u32 | image_size |
| 0x1c | 4 B | hardware_code：module/sub/mcu/periph |
| 0x20 | u32 | security_information（==1 时逐块解密） |
| 0x24-0x2c | 3×u32 | reserved1 |
| 0x30 | 16 B | image_plaintext_digest（明文 payload MD5） |
| 0x40 | 16 B | reserved2 |
| 0x50 | u16 | crc16（设备读取但不校验） |

后接 12 B 设备 ID。

### 5.2 0x86 处理（0x405c6c）

1. `memcmp(0x41b7dc, frame+0x62, 12)`（0x405c96），不等返回。
2. 事件 0x41b4d0 置 500 ticks。
3. 若会话字节 state+1 != 0 → **静默返回**（0x405ca4 → 0x405c8a），不发响应、不覆盖当前会话。
4. 84 B 按大端 dword 解码入 0x41b4e0（0x405cae-0x405f80），ID 段不复制。
   - 0x405f82 起把 +0x50..0x53 的 4 B 按半字节序存到请求结构 +0x50（0x41b530，u16 交换）与 +0x52（0x41b532，u16 高低拼接；即 header 的 crc16）。
5. 硬件码逐字节校验（0x405fb0-0x406042）：module(+0x1c) 必须 0 或 0xff；sub(+0x1d) 必须 1 或 0xff；mcu(+0x1e) 必须 0 或 0xff；periph(+0x1f) 必须 1 或 0xff；否则 status 9。
6. 按 image_type（+0x10）做地址一致性（0x406044-0x4061b2，`FUN_00406850` 为恒等）：
   - type 0：要求 startup(+8)==write(+0x14)，且 startup ≤ param(+0xc) ≤ startup+size；
   - type 1：要求 param(+0xc)==write(+0x14)，且 startup ≤ param ≤ startup+活动 app_size(0x41b6bc+0xc)；
   - type 2：以 write..write+size 窗口与 startup/活动 app_size 交叉比较；
   - 区间被现活动镜像覆盖（或 type 2 交叉命中）时 status 6 直接返回、**不启动会话**；类型越界走默认跳过。
   - 地址不匹配 status 8；type 0/1 要求相等失败即 8。
7. 启动会话（0x4060b6）：置 state+0=1、state+1=1；`FUN_00408118(1)`（update_state=0、提交计数=0）；加锁 `FUN_00406854(write, size)` 删除目标文件（write>=-1 → `/tmp/tmp_bin`；write<0 → `/etc/robomaster/config/app_param`，偏移 `write+0x80000000`）；块数 `ceil(size/256)` 以大端 u16 存 state+3/+4；state+4 连同 0xffffff；state+8=0xff；type 0 时把 size 写入活动记录 +0xc、app_status=1、app_version=-1 并持久化（`FUN_004063d0`）。
8. 响应 0x86 status（0 成功/4 删除或写失败/6/8/9），成功与失败路径都会随后 `FUN_00401648` 清 4 个环形缓冲（0x406000）。

### 5.3 0x82 处理（0x405a80）——追加写 + 可选解密

1. `memcmp(ID)`（0x405a94）。
2. 置 state=3，`FUN_00408118(3)`；事件 500。
3. 由 frame+0xe..0x11 解码地址：按大端拼 `A` 再字节交换 → **LE32 seq/地址**（0x405ab4-0x405ae6）。
4. 期望地址检查（0x405b02）：`expected = (state+8) | (state+4<<8)`；相等为重复块 → 只回 ACK 不写（0x405c30）。
5. 目标偏移索引 `=(seq*0x100 + request+0x14)`（0x405aea-0x405af4），交给写函数；`request+0x14` 为 file id（0=tmp_bin，0x80000000=app_param）。
6. 若 `request+0x20 == 1`：对 frame+0x12 的 **0x100 B 原地 AES-128-CBC 解密**（固定 256 B，`FUN_0040493c`，零 IV）（0x405c42-0x405c50）。
7. 末块判定：`seq == size>>8`（0x405b2e）→ 计数 `= ceil((size - seq*256)/4)`；否则计数 0x40 dword（256 B）。`FUN_004068bc(file_base+seq*256, data, count)`。
8. 加锁（0x41b680）写、`FUN_00401648` 清环、解锁；失败 status 4。
9. 成功：state+4=`(old&0xff000000)|(seq>>8)`、state+8=`seq&0xff`；进度 = `(seq+1)*100 / blocks` 存 state+2，并经 `FUN_004069b8` 发 cmd5/0x1502；ACK 0x82 以 status 开头、回显地址、再带 ID（与 RMTool `ACK_UPDATE_DATA{retCode,sequence,deviceId}` 对齐）。
10. 关键事实：写函数 `FUN_004076cc` 以 **`fopen(path,"a+")`**（0x4076d2，模式串 0x4094e0）打开，虽然先 `fseek(param<<2)`（0x4076e2），但 `a+` 使实际写入始终追加到 EOF → **tmp_bin 顺序 = 到达顺序**，seq 仅用于去重、末块裁剪和进度。实测：seq=3 的单独块落盘在 offset 0；两个顺序块拼接为连续文件。

### 5.4 解密实现（确认）

- 密钥 `91709ad326672ac382b66927e6d88421` @0x41a024；`FUN_00404910`（0x404910）调 `FUN_00403b00`（0x403b00）扩展 176 B 轮密钥 @0x41b420（AES-128，44 word；Rcon 表指针 0x403c74 → 0x408db8，工作字节 0x41a020）。
- `FUN_004022c8` 为无表 S-box（xtime 0x1b）。
- `FUN_004042ec` AES 解密单块（InvShiftRows/InvSubBytes/AddRoundKey，轮密钥 0x41b420）。
- `FUN_0040493c(in,out,len)` 为 CBC 解密（首块零 IV，链式使用上一密文块；每 16 B 一组）；每个 0x82 调用一次、IV 重新清零。
- 容器级：`.encx` 由同一 key、零 IV、每 256 B 重置链加密，尾部 16 B 为整体 MD5（`scripts/decrypt_encx.py` 已逐字节验证该方案）。

### 5.5 0x83 处理（0x405974）

1. `memcmp(ID @frame+0x1f)`。
2. state=4、`FUN_00408118(4)`（提交计数 +1）。
3. `FUN_00407fb0(md5_out, request+0x14(file id), request+0x18(size))`：门控 `*0x41b650==1`（首个 0x83 才为 1）→ `FUN_00407718` 执行 `dd if=/tmp/tmp_bin bs=1 count=<size> of=/tmp/md5_bin` + `md5sum /tmp/md5_bin |awk '{print $1}'` 解析出 16 B；`FUN_00407a4c` 对 tmp_bin 调 `FUN_00407aa0` 拆包 → `chmod("/tmp/file1.bin",0777)`（0x407a5c）→ `system("/tmp/file1.bin")`（0x407a6e，阻塞）；脚本返回 -1 时把 md5 输出清零。
4. 注意顺序：`FUN_00407fb0` 在返回前已经拆包并执行了脚本，0x4059b6 之后才把其算出的 md5 与期望 0x41b510（0x86 已从 +0x30 复制）比较。不等 → state=5、`FUN_00408118(5)`、status 3；活动记录不前移（但脚本已运行过，需由脚本自身保证幂等/成功后才改分区）。
5. 相等且 image_type(+0x10)==0 → 把期望 md5、app_version、startup、param 分别写活动记录 +0x18/+4/+0x10/+0x14，app_status=0，`FUN_004063d0` 持久化 loader_param；其它 type 只回复 status 0。
6. 响应 status（0 成功/3 md5/4 写失败）；成功再置 state+2=0xff、发进度 0xff、事件 10 ticks。
7. `FUN_00407fb0` 成功后重做 `user_init`（重读 MAC/loader_param/app_param）、`FUN_0040646c` 校验、`FUN_004085c0(1)` 置 update_state=1 → runapp 复核 appmd5 成功后 `sem_post` → 管理者销毁 bootloader、创建 monitor、checkapp 拉起 wifiapp。

### 5.6 包内 32 B 头（`FUN_00407aa0` 0x407aa0）

`magic 0x899a1bcd`（BE，0x407c48 比较）、version u32、body_len u32，然后 5×u32 file1..file5 长度（BE），数据按序；写 `/tmp/file%d.bin`（0x4096b4）。file1 为脚本，file2..5 为镜像/资源；`chmod 0777` 后直接 `system` 执行。无签名，仅 MD5。

### 5.7 状态与错误码

state（0x41b4d4）：0 初始、1 会话开始、2 start 请求、3 数据中、4 commit、5 md5 失败、0xff 完成；+1 会话有效（首块数据后被写为数据缓冲地址低字节）、+2 进度、+3..4 总块数 BE、+4..8 已写地址。响应 status：0 成功、3 校验失败、4 写失败、6 区间命中、7 无会话、8 地址不符、9 头部非法。

---

## 6. wifiapp 执行与监督

- `bootloader_runapp_thread`（0x4083d0）**不直接 exec**；它只做 appmd5 校验、置 check 禁止、`sem_post`。
- `monitor_checkapp_thread`（0x4082f0）每 1 s：若 check 禁止(0x41a0d8)==0 且 update_state==1：`ps | grep "wifiapp" | grep -v grep`（`FUN_00407828` 0x407828，popen 字符串 0x409548），未运行则复查标志后 `system("wifiapp &")`（0x409a4c），打印 `wifiapp did not execute`；否则打印 `wifiapp can't be executed`。
- 因此 wifiapp 由 `/bin/sh -c "wifiapp &"` 启动：继承 root、cwd、stdio、环境；`argv[0]=wifiapp`；无 exec 直接调用、无 baud 设置（串口设置只属于 loader）。监控每 1 s 重启一次；进入升级阶段由管理者 `killall -q wifiapp`（0x409efc）。
- wifiapp 启动时 `ipc_init` 会 `bind(/tmp/rm_deamon.client)`，并继承 rm_deamon 的 UNIX fd；它自己从不阅读 IPC（`com_rcv` 只在 select 集合中包含 `g_com_ipc_fd`，无分支处理）。

---

## 7. IPC

- rm_deamon：`FUN_00407ce4` 建两个 AF_UNIX dgram；server fd 4 绑 `/tmp/rm_deamon.server`；client 地址 `/tmp/rm_deamon.client`（只作为 recvfrom 记录/潜在回发地址）。
- `monitor_ipc_thread`（0x40828c）循环 `FUN_00407df4`（select+read，0x407df4）读 server，随后以 port=2 调 0x401af0 入第 3 个环；帧格式同上。
- 响应：TX 汇聚 0x406960 只处理端口 0/1/3，**端口 2 无出口**，故 IPC 为单向接收；`/tmp/rm_deamon.client` 的回发 sockaddr 实际无人使用。
- 清理 `FUN_00407c8c` 关闭两 fd 并 unlink 两个路径。
- wifiapp 侧 `ipc_send/ipc_receive`（cluster_07_comm.c:655/674）有实现但无调用者。结论：IPC 链路在当前固件中基本闲置。

---

## 8. 监控/定时器

- 软定时线程 `0x406750`：每 10 ms 调 0x4065a0，递减事件表 0x41b540 四个槽的倒计时；主循环（仅 supervisor 失败后）用 `FUN_00406708` 轮询事件（返回 1=非零、2=归零、3=id 不符）。
- 升级事件 0x41b4d0 在 0x86/0x81/0x82/0x83/0x85 中反复置 500 ticks（5 s），超时后 `FUN_00406230`（0x406230）会在主循环里再次做 app md5 复核，成功则 state=6、`FUN_00408118(6)`、清事件表、停软定时线程。
- 无 `/dev/rm_oled`、无 watchdog ioctl、无 sync/reboot：LED/看门狗由 wifiapp/内核/U-Boot 侧负责；重启由 update.sh 执行。

---

## 9. 失败与恢复语义

- app 损坏：appmd5 不等 → 永不发 `sem_post`，checkapp 不启动 → 停留在 bootloader，可继续经 USB/UART/WiFi 升级。
- Header 拒绝：0x86 返回 6/8/9（区间已覆盖、地址不一致、头部/硬件码非法），RMTool 视为失败并退出升级。
- 传输失败：0x82 返回 4，RMTool 状态机停发（RMTool 对 retCode 非 0 直接失败）。
- 校验失败：0x83 返回 3，活动记录不前移；但 `FUN_00407fb0` 的脚本在比较前已执行（见 §5.5），所以“校验失败”时分区可能已被脚本改写；tmp_bin 保留，可重发数据/重发 0x83；再次 0x83 时提交计数 1→2，updater 因门控 !=1 不再执行脚本，md5 仍比较（此时即使匹配也不会重新跑脚本）。
- 脚本失败：`FUN_00407a4c` 仅在此前 `filediv`/`chmod` 失败时返回 -1；`system` 的子进程退出码未被检查。脚本失败时活动 loader_param 已在 md5 成功后提交，无自动回滚；tmp_bin/分文件留在 /tmp（重启丢失）。
- 掉电：loader_param/app_param 在 JFFS2 rootfs 内持久；tmp 与 /tmp/tmp_bin 为 tmpfs，掉电丢。
- U-Boot 不参与：`env/analysis/uboot/uboot.bin`（基址 0x80010000）中 `bootcmd=bootm 0x9F030000`（0x1947c）、`fw_addr=0x9F030000`（0x19d43）、TFTP `fw_upg`（0x19d56）与长按 `recovery` 脚本（0x19e24）；内核分区即 mtd2，U-Boot 直接 bootm，无“加载 rm_deamon”环节。loader 状态只存在 rootfs 配置里，跨重启保留。

---

## 10. 集成点

- 启动脚本：`/etc/robomaster/bin/rm_init.sh`（仅 HOST_MODE=0 启动 rm_deamon）。
- wifiapp：`sysparam_init` 读 loader_param 显示/上报版本；`Module%d: Firmware Damaged` 对应 0xffffffff。
- RMTool（`/home/robomaster/Research/RMTools_decompiled`）：命令 128/129/130/131/133/134 与结构体 `IMAGE_HEADER`/`REQ_UPDATE_*` 完全对应；PC 侧 `m_curSeq` 从 0 顺序发送，块 256 B；仅 USB/WiFi 承载。
- 升级包：`.encx`（AES-128-CBC 零 IV、每 256 B 重置、尾 MD5），设备按 0x100 块解密；包内 32 B 表 + `/tmp/file1.bin` 脚本。

---

## 11. 未决问题

1. loader_param `app_param_start_addr` 的原始语义与 0xfffe 检查（指针覆盖后恒假，app_param 复制/`0x41b698+8` 的 module id 实际恒 0；正式 RMTool 是否总发 receiver.id=0 未验证）。
2. 0x81 的 status=7 与 session 字节真实语义（实测首块数据会把 +1 写成数据缓冲地址低字节）。
3. 0x86 硬件码检查中 module/mcu 允许 0 的通配规则；type 2 的差量窗口未完全解释。
4. IPC 单向且无调用者，是否为遗留设计。
5. 0x87 enter-app 未注册；成品包 file2..5 的真实用途与 update.sh 的 flash 写入/重启细节（本仓库样本是侧装 rmdump 的变体）。
6. `FUN_00406a30` 的波特/校验分支只部分被调用（固定 2 Mbaud 8N1）。
7. loader_param +0x18 的 app_md5 与 `/etc/.../appmd5` 内容不同（5d4b… vs 1fdcc…），启动时也不校验它；它到底指向哪一镜像/是否仅审计用未定。
8. `FUN_00406230` 的 md5 复核路径只在 supervisor 失败后的死代码主循环里运行，正常启动时是否真的被使用存疑。

---

## 12. 证据附录（地址 → 指令/字符串 → 含义）

| 地址 | 证据 | 含义 |
|---|---|---|
| 0x401340 | `jal 0x407e90, 0x40646c, 0x401b0c, 0x4065e4, 0x406334, 0x406940` | main 启动顺序 |
| 0x4013a0 | `__uClibc_main` 跳板 | entry |
| 0x407e90 | `puts("user_init")`；`FUN_0040759c` MAC；`FUN_00407680(loader_param,10)` | user_init |
| 0x40646c | magic `0x500000a` 比较 0x40649a；初始化 0x4064a4；重写循环 0x4064d0 | loader_param 校验/修复 |
| 0x4068bc | 选择器比较 0x4068c8；`/tmp/tmp_bin` 分支 0x4068e4；loader 分支读回 0x40690c | 配置/镜像写函数 |
| 0x4076cc | `fopen("a+")` 0x4076d2；`fseek` 0x4076e2；`fwrite` 0x4076ee | 追加写 |
| 0x401560 | 组帧：0x5A、长度 LE、CRC8@13、CRC16 尾部 | 帧构造 |
| 0x4016a8 | 状态机；0x4017a2 比较 0x5A；0x401752 CRC8；0x401706 CRC16；0x40171a 分派 | 帧解析 |
| 0x401900 | 表 0x41b3c4 按键查/调 handler | 分派 |
| 0x4019d0/0x401a54/0x401a00/0x401aa8 | init 0x77 / 0x1862，表 0x408bb0/0x4089b0 | CRC8/CRC16 |
| 0x406334 | `FUN_0040664c(100)`→0x41b4d0；`FUN_00404910`；0x406360.. 注册 0x80-0x86 | 状态初始化/命令表 |
| 0x4057b0 | 无 ID 检查；`FUN_00401560(...,0x80,...,0x18)` | QueryInfo |
| 0x405880 | `memcmp(ID@+0x16)`；state=2；status 7/0 | ReqUpdateStart |
| 0x405908 | `memcmp(ID@+0xe)`；session=0；回复常量 0x00010001 | QueryHardwareCode |
| 0x405c6c | ID@+0x62 0x405c96；硬件字节检查 0x405fb0；状态置位 0x4060c0 | SendImageHeader |
| 0x405a80 | ID@+0x112 0x405a94；state=3 0x405aa8；期望检查 0x405b02；解密调用 0x405c4c；末块 0x405bf8；写 0x405b42；进度 0x405b6a | UpdateData |
| 0x405974 | ID@+0x1f；state=4；`FUN_00407fb0` 0x4059ac；md5 比较 0x4059b6；提交 0x405a32 | UpdateEnd |
| 0x407fb0 | 门控 `*(0x41b650)==1` 0x407fb0-0x407fb6；`FUN_00407718`；`FUN_00407a4c` | updater |
| 0x407718 | `dd if=/tmp/tmp_bin bs=1 count=%d of=/tmp/md5_bin`；`md5sum … |awk` | 摘要 |
| 0x407aa0 | magic 比较 0x899a1bcd @0x407c48；`/tmp/file%d.bin` | 拆包 |
| 0x407a4c | `chmod(...,0x1ff)` 0x407a5c；`system("/tmp/file1.bin")` 0x407a6e | 执行脚本 |
| 0x407930 | `cat appmd5` / `md5sum wifiapp` / `md5 check failed!` | app 校验 |
| 0x4085f0 | `signal(1/2/3)` 0x408874；`sem_init`；建 0x408469/0x408389/0x4083d1 | 管理者 |
| 0x4085a8 | 1..3 → `FUN_004084b4` → `exit(0)` | 信号清理 |
| 0x4083d0 | 每 1 s 检查 update_state；成功置 0x41a0d8=0 + `sem_post` | runapp |
| 0x4082f0 | `ps|grep wifiapp`；`system("wifiapp &")` | checkapp |
| 0x40828c / 0x407df4 | server fd 0x41a0b4 读；port=2 入环 | IPC |
| 0x407ce4 | bind `/tmp/rm_deamon.server` 0x407d80 | IPC 初始化 |
| 0x407188 | bind 0.0.0.0:60000 0x407246；inet_pton 192.168.1.2 0x4072xx；目的地 0xf295/0xf30e | UDP |
| 0x406f00 | 打开 ttyATH0/ttyGS0；0x1e8480 | 端口 |
| 0x406fdc | select 3 fd；回调端口 3/0/1 | 收包 |
| 0x406960 | 按 0x41a20c 路由 1→UDP、0→UART、3→USB | TX 汇聚 |
| 0x406750/0x4065a0 | 10 ms 递减 4 个事件槽 | 软定时 |
| 0x41a024 | `91709ad326672ac382b66927e6d88421` | AES key |
| 0x403b00/0x4022c8/0x4042ec/0x40493c | 轮密钥/S-box/解密块/CBC | AES |
| 0x4095f8 / 0x409a4c / 0x409efc / 0x409024 | 失败/拉起/杀进程/进度字符串 | 运行时文本 |
| uboot.bin 0x1947c/0x19d43/0x19e24 | `bootm 0x9F030000`/`fw_addr`/`recovery` | U-Boot 背景 |

### 复现/证据文件

- `app/analysis/loader/excerpts/`：上述函数的反编译摘录与关键反汇编清单（`protocol_listings.txt`、`supervisor_file_listings.txt`）。
- `app/analysis/loader/tools/disasm.py`、`DumpListing.java`、`DecompileAt.java`、`DumpRefs.java`；Ghidra 脚本 `DecompileStringRefs.java`。
- 运行验证：`app/analysis/loader/tools/run_upgrade_harness.sh`、`feed_upgrade.py`、`harness_upgrade_test.py`（qemu-binfmt + bwrap + rm_devd 串口桩）。
