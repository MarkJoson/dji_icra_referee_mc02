# MC02（DJI RM-WIFI v2 / AR9342）U-Boot 分析

本文分析 `analysis/uboot/uboot.bin`（111,176 B，LZMA 解压自 mtd0 内 uImage，链接/入口
`0x80010000`）及其前置 boot stub（mtd0 `0x0–0x303c`）。目标：引导链、环境语义、恢复与升级、
安全结论、仿真需求。所有结论尽量落到地址/指令/字符串；无法直接证明的标 `[推断]`，可复现的标
`[确认]`。

- 原始 flash 片：`device_flash/20261201-041652/spi_flash_16MiB.bin`
  （sha256 `54758ae80ff3a8ac538b1b6170dec87312704ade226bded72f825c108c70e6b5`）
- mtd0 原文件：`device_flash/20261201-041652/00_mtd0_u-boot.bin`（131,072 B，
  sha256 `625785c590bf41fbf5064d0eee3e12813d7c33649668bd8ebe5355f4fe77f4ca`）
- 解压产物：`analysis/uboot/uboot.bin`（sha256 `b880dfa05d499f0d98cc1d119d24f3eb6914dc12ff4047fbadc35408514b7a2d`，
  与 lzma 流完整解压结果逐字节一致 `[确认]`）
- 版本串：`U-Boot 1.1.4-5e61c857-clean`；板名 `DJI RM-WIFI v2`；构建日期 `2019-01-10`

铁律：只读原文件；本目录之外未改动。

---

## 0. 结论速览

1. **存在两级引导**：mtd0 前部是 DJI/Atheros 风格的 XIP boot stub（异常向量、CP0/DDR/GPIO 初始化、
   RAM 探测、自搬运），把 mtd0 内 LZMA uImage 解到 `0x80010000` 后跳入；U-Boot 自身再次自搬运到 RAM 顶端。
2. **U-Boot 无网络栈**：命令表（`0x8002aee8–0x8002b248`，36 条）中没有 `ping`/`tftpb`，
   整个映像也没有 `TFTP`/`eth_init`/`PING` 字符串。env 里的 `fw_upg`/`uboot_upg` 脚本因此
   `[推断]` 在 U-Boot 内不可用（命令查找只扫该表，见 `FUN_80016ab4`）。
3. **无任何固件密码学**：无 AES/SHA/MD5/签名代码或字符串。boot stub 只校验 uImage magic 与 LZMA 头；
   `bootm` 对实际的 OpenWrt 头完全不校验（“skipped”），uImage 路径仅校验头 CRC，
   数据 CRC 需 `verify_data=y`（默认未设）。`0x899a1bcd` DJI 内头不被解析，`update.sh` 不被执行。
4. **恢复=物理按键**：GPIO14（低有效）在启动瞬间按住即进入恢复脚本；3–9 s 进 U-Boot 控制台
   （`u-boot> `，无口令），≥10 s 或 <3 s 继续正常启动。`bootdelay` 仅是死环境变量，无倒计时。
5. **正常启动**：`bootcmd=bootm 0x9F030000`；`0x9F030000` = flash `0x30000` = kernel 分区
   = `fw_addr` = firmware 分区（mtd5）起点。内核为 OpenWrt r48549 头 + LZMA，装到 `0x80060000`
   （前 4 KiB 为 NOP 滑板，真实入口 `0x80061000`），rootfs 由内核从 mtd3 挂载。
6. **升级链**：U-Boot 侧只有半成品 TFTP 脚本；实际 `.encx` 升级由 Linux 内的 `rm_deamon`
   （loader）完成，U-Boot 不碰加密包、不跑 `update.sh`。
7. **环境**：env 在 mtd1 `0x9f020000`（64 KiB），有 CRC32 校验与默认 env 回退；
   `macaddr`/`country_code`/`firmware_version` 只由 Linux 侧 `fw_printenv`/`fw_setenv` 消费，
   U-Boot 自身不读取。`ethaddr` 由板级代码从 mtd0 保留区 `0x9f01fc00` 读取（默认
   `00:03:7F:09:0B:AD`），**不读 mtd4 ART**。

### 0.1 引导链总图 `[确认]`（首跳入口 `0x9f000000` 为 `[推断]`，表结构支持）

```
BootROM(0xbfc00000) → SPI 映射窗口 0x9f000000 取指
   │
   ▼
0x9f000000 128×8B 异常向量表（0x0–0x3ff）；复位项 0x0/0x8 → 0x9f000400
   │
   ▼
0x9f000400-0x4b8 CP0 全清、Status=0x10000004、Config=2
   │  bal 0x4c4（0x4c0 存 gp 表 0x9f002fb0）
   ▼
gp 表驱动：GPIO 复用(0x9f001ea0) → DDR/PLL(0x9f001fb0) → 缓存(0x9f002730/0x9f002a60)
   │  sp=0xbd007000
   ▼
0x9f0006b4 RAM 探测（8 MiB 步进，上限 256 MiB）→ 算 RAM 内搬运基址 uVar3
   │  复制 0x9f000000-0x9f04303c 至 uVar3（stub+uImage+env+kernel 头）
   ▼
副本 0x5b8 重定位 gp → 副本 0x7f0：取 flash 头、仅查 magic 0x27051956
   │
   ├─ 失败 → 0x9f0006ac 挂起
   ▼
LZMA 解 0x9f00307c → 0x80010000（size 0xA12F，load/ep 0x80010000）
   │  a0 = RAM 字节数
   ▼
0x80010000 二次自搬运：init 表（CP0/ENV CRC/波特率/16550/OLED banner）
   │
   ▼
0x8001e0fc board_init：重定位命令表/bd、env relocate、MAC(0x9f01fc00 或默认)
   │
   ▼
0x8001c734 main_loop：GPIO14 为低？
   ├─ 否 → 直接 run bootcmd
   ├─ 是 → recovery 脚本：3–9 s → stop_boot=1 → u-boot> 交互
   │                     ≥10 s 或 <3 s → 继续启动
   ▼
bootcmd = bootm 0x9F030000（mtd5/mtd2 起点，OpenWrt r48549 头）
   │  不校验；LZMA 解到 0x80060000
   ▼
内核前 4 KiB 为 NOP 滑板 → 真实入口 0x80061000；root=31:03 挂 rootfs
```

---

## 1. 闪存布局与映像结构

`metadata.txt` 的分区表（与内核对 `spi0.0` 的 mtdparts 一致）`[确认]`：

| mtd | 偏移 | 大小 | 名称 | 备注 |
|---|---|---|---|---|
| mtd0 | `0x00000` | `0x20000` | u-boot | stub `0x0–0x303c` + uImage `0x303c–0xd1aa`（末字节 0xD1AA） + 0xFF 填充；`0x1fc00` MAC、`0x1ffe0` PLL magic 保留 |
| mtd1 | `0x20000` | `0x10000` | u-boot-env | CRC 头 + env 文本；映射地址 `0x9f020000` |
| mtd2 | `0x30000` | `0x110000` | kernel | OpenWrt r48549 头 `0x200` + LZMA |
| mtd3 | `0x140000` | `0xeb0000` | rootfs | JFFS2 |
| mtd4 | `0xff0000` | `0x10000` | art | 首 12 B 两个 MAC，其余 0xFF；U-Boot 不读 |
| mtd5 | `0x30000` | `0xfc0000` | firmware | = mtd2+mtd3，升级目标 |

mtd0 内 uImage 头 `0x303c`（大端标准 64 B 头）`[确认]`：

| 偏移 | 值 | 含义 |
|---|---|---|
| `0x303c` | `27051956` | magic |
| `0x3040` | `54046565` | 头 CRC，校验通过（对头 64 B、CRC 字段清零后计算） |
| `0x3044` | `5c376056` | 时间戳 2019-01-10 |
| `0x3048` | `0000a12f` | 数据长 41,263 |
| `0x304c` | `80010000` | 装载地址 |
| `0x3050` | `80010000` | 入口 |
| `0x3054` | `86214a40` | 数据 CRC，对 `0x307c` 起 41,263 B（含 13 B LZMA 头）计算通过 |
| `0x3058` | `05 05 05 03` | os=Linux、arch=MIPS、type=Firmware、comp=LZMA |
| `0x305c` | `U-Boot 1.1.4-5e61c857-clean` | 名称（32 B） |
| `0x307c` | `5d 00 00 00 02 48 b2 01 00 00 00 00 00` | LZMA-alive 头：props `0x5d`、dict 32 MiB、解压长 111,176 |

头 CRC 与数据 CRC 都正确，但 **stub 二者都不校验**（见 §2.5）。

### 1.1 “AEs1” 标记（`0x9fd2`）

- `[确认]` `AEs1` 位于 mtd0 文件偏移 `0x9fd2`，落在 uImage 的 LZMA 压缩流内部：
  LZMA 数据起点 `0x3089` → 流内偏移 `0x6f49`（带 13 B 头文件中为 `0x6f56`，即 28,502）。
- `[确认]` 该 4 字节被 uImage 数据 CRC 覆盖；把解压流中这 4 字节改成 `XXXX` 或 `00000000`
  后 `lzma -dc` 立即报 `Corrupt input data`。
- `[确认]` 解压后的 `uboot.bin` 中不存在 `AEs1`；`.encx` 全包中也无。
- 结论：它是**压缩流里的普通字面量字节**，不是可离线替换的标记或填充；`[推断]` 与 DJI
  `AEs`/加密无关（U-Boot 映像本身未加密）。

---

## 2. Boot stub（mtd0 `0x0–0x303c`，VA `0x9f000000`）

BootROM 从 SPI 映射窗口 `0x9f000000`（物理 `0x1f000000`）取指。stub 是位置无关、gp 表
（`0x9f002fb0`）驱动的一体化引导器。反汇编见附录 A。

### 2.1 异常向量表 `0x0–0x407`

- `[确认]` 128 个 8 B 表项（`beq $zero,$zero,rel` + 延迟槽，`0x0–0x3f8`）：
  - 表项 0（`0x0`）与 1（`0x8`）→ `0x9f000400`（复位/CP0 初始化）；
  - 其余表项（含 `0x10–0x1f8`、`0x208` 之后各段）→ `0x9f000618`（`beq $0,$0,-1` 自旋）；
  - 中断向量 `0x200/0x280/0x300/0x380` → `0x9f00061c` 自旋，延迟槽先 `li k0,<向量偏移>`
    （`241a0200/0280/0300/0380`）。
- `[推断]` 这是给 AR934x 异常向量布局（0x180 通用异常、0x200/0x280/0x300/0x380 中断）
  预留的标准表；除复位外全部“挂起 + 记录向量号”。
- `0x400` 起为真代码（CP0 初始化），表占 `0x0–0x3ff`。

### 2.2 复位入口与 CP0/缓存

入口链（全部 `[确认]`，反汇编见附录 A.1）：

1. `0x400–0x4b8`：把 Index/Random/EntryLo0/1/Context/PageMask/Wired/HWREna/BadVAddr/Count/
   EntryHi/Compare 清零，`Status=0x10000004`（CU0+IE），清 Cause/EPC/Config/LLAddr/Watch*/
   XContext/Debug/DEPC/PerfCnt/ErrCtl/CacheErr/Tag*；再清 IE、清 Cause、恢复 Status、
   `Config=2`。
2. `0x4b8 bal 0x4c4`，链接字 `0x4c0=0x9f002fb0`（gp 表）；`gp=ra→lw→表基址`，调用
   `*(gp+8)=0x9f001ea0`（GPIO 复用初始化）与 `*(gp+0xc)=0x9f001fb0`（PLL/SRIF/DDR PHY），
   跳到 `0x4f8`。
3. `0x4f8` 调 `*(gp+0x14)=0x9f002730`（Index_Store_Tag I/D，覆盖 kseg0 `0x80000000–0x8000ffff` 64 KiB），读复位原因
   `0xb8060090 & 0xf`：为 0（冷启动）→ `Config K0=2`，否则 K0=3；调 `*(gp+0x18)=0x9f002a60`
   （对 `0x80000000–0x80002000` 做 Cache Fill），`sp=0xbd007000`，跳 `*(gp+0x1c)=0x9f0006b4`。

### 2.3 DDR/PLL/GPIO 初始化

- `0x9f001778` `[确认]`：AR934x DDR 控制器（`0xb8000000` 段）时序/刷新/驱动训练。先读
  `0x180600b0`（芯片 rev/位宽）与 `0x18040004 bit14`（按键/strap 状态）选参数，写
  `0xb8000000/4/8/c/10/14/18/2c/34–78/e4/108/11c/120`，最后做读写训练。
- `0x9f001fb0` `[确认]`：DDR/PLL/PHY（`0x18050000` PLL、`0x18107000`、`0x18116000` SRIF）；
  若 `0x9f01ffe0` 处 magic 为 `0x504c4c73`（“PLLs”），使用 flash 里的时钟档；否则用内置表。
- `0x9f001ea0` `[确认]`：GPIO 复用/预置（GPIO 块 `0x18040000`）：
  `FUNC(0x6c)|=2`（禁用 JTAG）；`OE(0x00)` 清 bit10–13（输出）、置 bit9/14（输入；
  本 SoC 的 OE 位 1=输入、0=输出），`OUT(0x08)|=0x3c00`（LED 初始高=灭）；
  `OUT_FUNC2(0x34)|=0x180000`（pin10=功能 `0x18`，函数名表 `0x8002a768` 中对应
  `uart0_tx`）、`OUT_FUNC3(0x38)&=0xff000000`（pin12–14 清成 GPIO 0）、
  `OUT_FUNC5(0x44)|=0x900`（pin25=功能 9 = `spi_cs0`，超出 0–22 的 list 范围）。
  即：UART0_TX 上 GPIO10，LED 上 GPIO11–13，按键上 GPIO14。
- UART：`[确认]` stub 只做 TX 引脚复用，**不写 UART0 寄存器**（`0x18020000` 段）；
  RX 复用/波特率沿用 BootROM 既有配置。U-Boot 自己的 16550 初始化在 `FUN_80021bf8`（见 §3.3）。

### 2.4 RAM 探测与自搬运

- `0x9f0016b4/0x9f000620` `[确认]`：`FUN_9f001610`（DDR 初始化 + `FUN_9f001694` 探测）返回值
  （RAM 字节数）写进参数块 `+0x10`。探测以 8 MiB 步进向 `0xa0000000+n*0x00800000` 写入并回读
  首字节，检测别名；32 次全过则直接返回 `0x10000000`（即**上限 256 MiB**，无法区分更大内存）。
  本板 `[推断]` 64 MiB（Linux `tmpfs` 默认 30 MiB ≈ 内存一半）。
- `0x9f0006b4` `[确认]`：以探测值 `R` 计算搬运基址
  `uVar3 = 0x9f000000 + ((R + 0x80000000 & 0xfffff000) − uImage.ep) & 0xffffc000`
  （ep=`0x80010000`；R=64 MiB 时 `uVar3=0xa2ff0000`，物理 `0x02ff0000`）。
  构造参数块（`+0`、`+0x10=R`、`+0x38`、`+0x3c=0x80000000`、`+0x40=R` 等），清零
  `uVar3−0x80000` 的 512 KiB，调 `0x9f000554`。
- `0x9f000554/0x5b8` `[确认]`：把 `0x9f000000–0x9f04303c`（0x4303c B：stub + uImage +
  env + kernel 头前部）整段复制到 `uVar3`（覆盖全部 `0x9f00xxxx` 绝对引用所需的 0x40000
  延伸），按 `delta=uVar3−0x9f000000` 重定位 gp 表项 2..34，清掉副本头的
  `0x3038–0x304c` 字段，跳副本 `+0x5b8`。
- 副本 `0x5b8` 收尾后调副本 `0x7f0`；`sp = uVar3−0x100078`，栈、堆、参数块均在 RAM
  顶端下方，避免盖住 flash 还是 XIP 的源。

### 2.5 解压与跳转

`0x9f0007f0`（副本地址 `uVar3+0x7f0`）`[确认]`：

1. 在副本头 `+0x3044/+0x3048/+0x3040` 写入 `uVar3` 和 `uVar3−0x80000`（占位），
   `memset(uVar3−0x80000,0,0x80000)`。
2. 通过重定位后的 gp 指针与 `0x9f000000−uVar3` 反算，从 **flash `0x9f00303c`** 取真实头 64 B；
   只比较 magic `0x27051956`，**不校验头 CRC/数据 CRC**。
3. 取头内 `+0xC`（size=`0xa12f`）作压缩长、`+0x10`（load=`0x80010000`）作目的、
   `+0x14`（ep=`0x80010000`）作入口，调 `0x9f0009a0`（LZMA 包装：解析 props、按
   `(0x300 << (lc+lp)) + 0x736)*2` 申请堆、调 `0x9f000c34` 解码，校验 LZMA 头中解压长）。
4. 成功后 `jalr ep`，`a0 = *(k0+0x10)`（RAM 字节数），把控制权交给 U-Boot；失败走
   `0x9f0006ac` 挂起。

LZMA 头里的解压长（111,176）与输出大小一致；整个 stub 无 CRC/哈希函数 `[确认]`。

---

## 3. U-Boot 本体

本移植把常规 `board_init_f`/`board_init_r` 合并成一个 `0x8001e0fc`：它既做搬运与内存布局，
又做全部设备/env 初始化并直接进入 main_loop。`[确认]` 映像内无 `board_init_r` 独立符号/调用。

### 3.1 入口与二次自搬运

- `0x80010000`：`bal 0x8001000c`；`0x80010008` 数据 `0x8002aba0`（gp 表）；`gp=ra→lw`，
  `sp=0xbd007000`，`jr *(gp+8)=0x8001e46c`（保留 `a0=R`）。
- `0x8001e46c` `[确认]`（与 stub `0x6b4` 同构）：清零参数块，顺序调用初始化表
  `0x8002ab84`：`0x8001e5c0`（CP0 Count/Compare=0）、`0x800184e0`（**env CRC 校验**）、
  `0x8001dffc`（解析 `baudrate`→gd+8）、`0x80021bf8`（16550 初始化）、`0x80017640`
  （`gd+0xc=1`；若 env `silent` 存在则置 gd 标志 bit4）、`0x8001dfa0`（打印 banner）
  （表尾 `0`）。
- 随后按 `uVar3 = (0x80010000 + ((R + 0x80000000 & 0xfffff000) − 0x80030594)) & 0xffffc000`
  选二次搬运基址（R=64 MiB → `0x83fdc000`；R=256 MiB → `0x8ffdc000`），把
  `0x80010000–0x8002b248`（0x1b248 B）搬到 `uVar3`，重定位 gp 表与数据指针后跳副本
  `0x8001008c → 0x8001e0fc`。
- `0x8001e0fc`（board_init）`[确认]`：`delta=uVar3−0x80010000` 写入 gd+0x14；重定位命令表
  `[0x8002ad14,0x8002ad18)`、若干函数指针与 bd；bd+0x20=flash 基 `0x9f000000`，
  bd+0x24=`FUN_8001fc30()`（SPI JEDEC/尺寸探测结果，16 MiB），bd+0x28=0；env  relocate
  （见 §5.1）；串口/malloc/OLED 初始化；MAC 处理（§5.3）；最后死循环
  `(*PTR_FUN_8002ae20)(); ... (*DAT_8002ae28)()`，即 `0x80020178`（板信息/OLED 横幅）→
  `0x8001c734`（main_loop）。

### 3.2 内存布局

| 区间 | 内容 | 证据 |
|---|---|---|
| `0x80010000–0x8002b248` | 链接域：入口/CP0 引导、正文、命令表、rodata | 映像长 0x1b248 |
| `uVar3`（RAM 末 −0x24000 量级） | U-Boot 运行副本 + 末尾 bd/gd | `FUN_8001e46c/8001e0fc` |
| `uVar3−0x90000 … uVar3` | 0x90000 B malloc 池（先清零） | `FUN_8001e0fc` memset |
| `uVar3−0x90054` | 参数块/gd（0x24 B） | `FUN_8001e46c` 复制 |
| `uVar3−0x90030` | bd_info（参数区，紧邻池下） | `*piVar4=uVar3−0x90030` |
| `0xbd007000` | 初始栈（kseg1） | `0x80010018/0x80010030` 系列 |
| `0x80060000` / `0x80061000` | 内核装载（NOP 滑板）/真实内核入口 | 头 `+0x74/+0x78`、vmlinux 前 0x1000 为 0 |

`[推断]` `0xbd007000`（物理 `0x1d007000`，464 MiB）在 64 MiB 板上依赖 DDR 地址回绕；
仿真器应按“超出物理 RAM 地址回绕/镜像”实现，或直接给 ≥512 MiB。

### 3.3 设备初始化

- **SPI flash**：控制器 `0xbf000000`（`CTRL/ADDR/CMD/RDATA` 为 `0x00/0x10/0x14/0x18`），
  JEDEC/SFDP 探测（`FUN_80021274/80020f64`）、擦写（`FUN_8001fff4/80020b04`）；
  芯片表含 GD25Q128/W25Q128 等（字符串 `0x8002a0b0` 起）。flash 同时以 `0x9f000000`
  内存映射被直接读。
- **串口**：`baudrate=115200` → gd+8；`FUN_80021b50` 写 `0xb8020000`（DLL）、`0xb8020004`
  （DLM=0）、`0xb8020008=0`、`0xb802000c=3`（8N1）；`FUN_80021c44` 轮询
  `0xb8020014 bit5` 后写 `0xb8020000`。控制台设备表在 gd+0x20。
- **OLED**：`FUN_8001f850` 初始化 SSD1306 类屏：GPIO0=SDA、GPIO1=SCL、GPIO2=DC、
  GPIO3=RESET，`FUN_8001f1a4` 逐位输出；`FUN_8001f308` 清 8×64 B 帧缓存，`FUN_8001f694`
  画字符串，`FUN_8001f21c` 按页（`0xb0–0xb7`）刷屏。main_loop 先显示 `Initializing...`，
  恢复时显示 `Recovery...`。`[推断]` 物理 OLED 为 128×64。
- **LED**：`ledon`=`0x800128cc`→`FUN_80021e30`，`GPIO_OUT(0x18040008) &= ~0x3c00`
  （清 bit10–13，低有效点亮）；`ledoff`=`0x80012904`→`FUN_80021e50`，`|= 0x3800`
  （置 bit11–13 灭，bit10 不复位）。即 LED=GPIO11/12/13 低有效，GPIO10 为常亮电源灯
  `[推断]`。
- **按键**：`button`=`0x80012894`→`FUN_800206a0` 读 `GPIO_IN(0xb8040004) bit14`；
  `((x^0x4000)&0x7fff)>>14` 对 bit14 取反。按下=0，命令返回 0（成功=真）。bit14 由
  stub 设为输入（OE 位=1）；上拉由板级/外部提供，未按时读到 1 `[推断]`。
- **复位**：`reset`=`0x80021e70` 打印 `Resetting the board...`、`sleep 500ms`、写
  `0x01010000` 到 `RESET(0x1806001c)` 并轮询；`rstbywdt`=`0x8001293c` 读
  `0x18060008 bit31`（看门狗复位标志）。
- **GPIO 命令**：`0x80015740` 按首字母派发 `c/i/s/t`→`0x80015ebc`，`f`→fin/fout，
  `j`→JTAG 开关（`GPIO_FUNC bit1`），`l`→`list`（打印 0–22 引脚 DIR/VAL/FUNC）。
  `set/clear` 同时把 `OUT_FUNC` 对应 2 位置 0（纯 GPIO）。
- **PCIe/WMAC**：`[确认]` U-Boot 不初始化两者（无 `PCI`/`pci`/`WLAN` 字符串、无
  `0x180c0000`/`0x18100000` 访问）；WMAC 由内核 `ath9k` 驱动（dmesg
  `mem=0xb8100000, irq=47`）。PLL/SRIF（`0x18116000`）只在时钟计算里被读。

### 3.4 主循环与“继续启动”

`FUN_8001c734` `[确认]`（反汇编见附录 A.3）：

1. 初始化 hush、OLED、`bootcmd` 缺省值：若 getenv(`bootcmd`)=NULL，则
   `setenv("bootcmd","bootm 0x9F030000")`（`0x8002947c`）。
2. `FUN_800206a0()`：GPIO14 为 0（按下）→ 走恢复；否则直接 `run bootcmd`。
3. 恢复分支：若 `silent` 标志（gd+4 bit2）置位，`FUN_80017510(1/2,"serial")`
   强制 stdout/stderr 回串口并清标志；`run recovery`；读取 `stop_boot`。
4. `stop_boot` 非空且 `atoi≠0` → 进入 hush 交互（提示符 `u-boot> `，`FUN_80018d38`），
   跳过 `bootcmd`；否则删除 `stop_boot`/`cnt` 后执行 `bootcmd`；执行失败打印
   `failed to execute 'bootcmd'!`。

正常启动前没有按键轮询、没有 `bootdelay` 倒计时；`bootdelay=0` 仅存在于 env 文本
（`[确认]` 代码中无该字符串的 getenv）。无控制台口令（全映像无 `password` 字符串）。

---

## 4. 命令表（`U_BOOT_CMD` 节，`0x8002aee8–0x8002b248`）

表起止指针在 `0x8002ad14/0x8002ad18`；`FUN_80016ab4` 线性比较命令名。全部 36 条
（`[确认]`，解析脚本见附录 A.4）：

| 名称 | 函数 VA | maxargs | 用法/说明 |
|---|---|---|---|
| iminfo | `0x80010a5c` | 2 | `address` 打印映像头；OpenWrt 头不做校验 |
| boot | `0x80010540` | 1 | 执行 `bootcmd` |
| bootm | `0x80010c98` | 2 | `[addr]` 引导映像；magic 接受 `0x01000000`/`0x02000000`/`0x27051956` |
| reset | `0x80021e70` | 1 | 写 RESET 复位 |
| go | `0x80011120` | 16 | 跳到地址并把参数作 `argc/argv` |
| erase | `0x80011438` | 3 | `start end`、`start +len`、`N:SF[-SL]`、`bank N`、`all` |
| mtest | `0x800118e0` | 3 | RAM 测试 |
| cp / cp.b/.w/.l | `0x80012670` | 4 | 内存/Flash 复制；目标是 flash 时走编程 |
| mw/nm/mm/md | `0x80012530/800124d4/80012478/80011f80` | 4/2/2/3 | 内存写/改/显 |
| rstbywdt | `0x8001293c` | 1 | 真=上次为看门狗复位 |
| ledoff / ledon | `0x80012904 / 0x800128cc` | 1 | GPIO11–13 灭/亮 |
| sleep | `0x80012974` | 2 | 毫秒（基于 CP0 Count） |
| button | `0x80012894` | 1 | 返回 0=按下、1=未按 |
| defenv | `0x80012850` | 1 | 擦除 env 分区（`0x9f020000–0x9f02ffff`） |
| run | `0x8001ca98` | 16 | hush 执行变量 |
| saveenv | `0x80012da8` | 1 | 计算 CRC 后写 mtd1 |
| setenv/printenv | `0x80013424 / 0x80012af0` | 16 | 设置/打印 |
| itest | `0x80013bb0` | 4 | `.b/.w/.l/.s`、`*` 解引用、比较运算 |
| setexpr | `0x800136b0` | 6 | 表达式赋值 |
| loady/loadb | `0x800145d4` | 3 | Ymodem/Kermit 串口下载 |
| clearclk / setclk | `0x80015578 / 0x80014d80` | 1/2 | 擦除/选择 flash 时钟档（magic “PLLs” @ `0x9f01ffe0`） |
| gpio | `0x80015740` | 4 | `c/i/s/t`、`fin/fout`、`jtag`、`list [functions]` |
| `?` / help | `0x80016bc0` | 16 | 排序打印帮助 |
| exit/test/echo | `0x80016418/80016478/800162a8` | 2/16/16 | hush 内建 |
| version | `0x8001624c` | 1 | 打印版本与构建日期 |
| true | `0x800186d0` | 1 | 恒真 |

**没有** `ping`、`tftpboot`/`tftpb`、`bootp`、`dhcp`、`nfs`、`mmc` 等 `[确认]`。

### 4.1 `bootm` 实现（`0x80010c98`）

- 读 `verify_data`（`0x80026de4`），仅当值以 `y` 开头才做数据校验。
- 无地址参数时用 `loadaddr`（getenv 后按 0x 前缀解析，设备值 `0x80800000`）。
- 取首字判断格式：`0x02000000`/`0x01000000` 为 OpenWrt 头；`0x27051956` 为 uImage；
  其他报 `unsupported image header`。
- OpenWrt 路径：`FUN_80010114` 按如下偏移打印（`[确认]`）：
  `+0x04` vendor(0x18 B)、`+0x1c` image 名(0x24 B)、`+0x40` hardware ID、`+0x98..0x9d`
  三段 u16 版本、`+0x7c` 整包大小、`+0x84` 内核大小、`+0x8c` rootfs 大小、`+0x74` 装载、
  `+0x78` 入口。随后把 `+0x74`/`+0x84`/`+0x78` 搬进内部头，强制 os/arch/type/comp=
  5/5/2/3，数据指针 `+0x200`；**不校验头 CRC、+0x4c 的 20 B 哈希或任何签名**，
  `FUN_80010598` 直接打印 `skipped`。
- uImage 路径：打印真实头；`FUN_80010598` 对 64 B 头（CRC 字段清零）计算 CRC32 并比较
  `+0x04`，失败即 `header checksum mismatch!`；数据 CRC 仅 `verify_data` 时比较 `+0x18`。
- 数据指针处调 `FUN_800227d0`（LZMA，输出上限 `0x1000000`），成功后打印
  `Uncompressing ... OK`，调 `FUN_800103cc` 规范化 bootargs 的 `console=` 记号
  （无论值，统一清成空值；若 env `silent` 则跳过），再 `FUN_8001e7d4` 启动内核。
- `FUN_8001e7d4` `[确认]`：在 `0xa0000000+` 建 argv，读 `bootargs` 与 `mem=`，打印
  `Starting kernel...`（OLED/串口），按 `lsdk_kernel`（`0x8002962c`）选择入口 ABI：
  非空且 >0 时 `ep(argc, argv, gd_flags, bd+0x24>>20)`（LSDK 四参），否则
  `ep(argc, argv, initrd_ptr)`。

---

## 5. 环境

### 5.1 存储与校验

- 存储：mtd1 映射 `0x9f020000`，长度 0x10000；`PTR_DAT_8002ad74` 初值即 `0x9f020000`
  （映像数据 `0x8002a0f0`）。
- 格式：前 4 B 大端 CRC32，其余 `name=value\0...\0\0`。
- 启动时 `0x800184e0` 计算 `CRC32(buf+4, 0xfffc)` 与 `*(u32)buf` 比较：一致 →
  `gd->env_valid=1`、env 指针指向 flash+4；不一致 → `gd->env_valid=0`、env 指针指向
  内嵌默认 env（`0x80029a40`）。
- `FUN_80017bd0` 随后 malloc 0x10000：有效则从 flash 复制，无效则打印
  `bad env CRC, using default, use 'saveenv'...`、清零并复制默认 env（0x664 B，含尾部
  “Win” 越界 3 B，无害）并重算 CRC。
- `saveenv` 写回前重算 CRC；无冗余副本、单扇区；用户态 `fw_printenv/fw_setenv`
  （rootfs `uboot-envtools`，`/etc/fw_env.config` 指向 `/dev/mtd1`）可读写同一分区。
- 当前 mtd1 CRC `0x95cc4bbe` 与内容一致 `[确认]`；尾部有杂散变量 `f`、`_boot=1`、`ot=1`。

### 5.2 默认 env（映像 `0x80029a40`，0x664 B）与当前 env 差异

默认 env 共 24 条，当前设备 env 29 条。差异（`[确认]`）：

| 键 | 默认 | 设备 |
|---|---|---|
| macaddr | `60:60:1f:01:02:03` | `34:d2:62:9e:df:f4` |
| country_code | `388` | `392` |
| firmware_version | `5.0.0.0` | `5.0.0.6` |
| stdin/stdout/stderr, ethaddr | 无（启动时补） | `serial`×3，`00:03:7F:09:0B:AD` |
| 尾部杂项 | 无 | `f`, `_boot=1`, `ot=1` |

`macaddr`/`country_code`/`firmware_version` 在 U-Boot 映像中**没有裸名串**，也未被
getenv `[确认]`；只有默认 env 文本里以 `NAME=...` 形式存在。

### 5.3 各变量语义与消费方

| 键 | U-Boot 内用途 | 其他消费方/证据 |
|---|---|---|
| bootargs | 内核命令行（`0x80026c10`），bootm 时清空 `console=` 值 | 内核 CMDLINE |
| bootcmd | main_loop 执行（缺省补 `bootm 0x9F030000`） | 可被 `fw_setenv` 改 |
| bootdelay | 仅存于 env，无倒计时 | — |
| baudrate | `FUN_8001dffc` 解析→gd+8 串口分频 | — |
| ipaddr/serverip/autoload/bootfile | 仅脚本用（无网络命令） | — |
| hostname | 未用 | — |
| loadaddr | bootm 缺省地址、脚本 TFTP 目的（`0x80800000`） | — |
| ncport=6666 | U-Boot 内无引用 | rm_deamon/wifiapp 中也未见字面量 `[推断]` RMTool 约定 |
| lsdk_kernel=1 | 选 LSDK 四参内核入口 ABI | — |
| uboot_name/addr/size | `uboot_upg` 脚本 | — |
| uboot_upg/fw_upg | TFTP 升级脚本 | `[推断]` 因无 tftp/ping 不可用 |
| fw_addr=0x9F030000 | `fw_upg` 写入地址（= mtd5/mtd2 起点） | — |
| recovery | main_loop `run recovery` 的脚本 | — |
| stdin/stdout/stderr | `FUN_80017794` 选择控制台 | — |
| ethaddr | 板级代码 `FUN_800205c4` 从 `0x9f01fc00` 读 6 B，非法（首字节&3≠0）则用默认；再 setenv | 内核网卡 |
| macaddr | U-Boot 不读 | `wifiapp`：`fw_printenv\|grep macaddr`、`fw_setenv macaddr %s`（off `0x7381c/0x73804`） |
| country_code | U-Boot 不读 | `rm_init.sh:5`、`wifiapp` `fw_setenv country_code %d` |
| firmware_version | U-Boot 不读 | `rm_init.sh:6` 写入 `/etc/robomaster/config/firmware_version` |
| silent | `FUN_80017640` 置 gd 标志 bit4（抑制输出） | 非默认 |

### 5.4 为什么 `bootcmd` 是 `bootm 0x9F030000`

`0x9F030000` = flash `0x30000` = mtd2（kernel）起点，也等于 mtd5（firmware）与 `fw_addr`。
该处是 OpenWrt r48549 自研头（magic `0x01000000`，**不是** uImage），`bootm` 从
`+0x200` 取 LZMA 解到
`0x80060000`，内核再从 mtd3（`root=31:03`）挂 rootfs。升级整包 `firmware.bin` 时
`fw_upg` 也从同一地址写，故内核分区与升级目标天然重合。

### 5.5 内核 OpenWrt 头（`0x9f030000`）

`[确认]` 字段布局与 §4.1 一致；关键值：`+0x40` hardware ID `0x12340002`、
`+0x74` load `0x80060000`、`+0x78` ep `0x80060000`、`+0x7c` 整包 `0x00f80000`、
`+0x80` 头长 `0x200`、`+0x84` 内核压缩长 `0x10fe00`、`+0x88` `0x00100000`、
`+0x8c` rootfs 大小 `0x00630015`、`+0x4c..0x5f` 20 B 不透明哈希
（`3181a6fa da1fbffd 47a52ed4 e4e76d82`）。`+0x200` 起 LZMA（解压长 3,139,460）。
该 20 B 哈希与 payload 的 CRC32/MD5/SHA1、压缩块、整分区等常见组合均不匹配
（`[确认]` 测试过多种覆盖），用途不明；U-Boot 不校验。

---

## 6. 安全与升级链

### 6.1 固件校验/密码学结论

| 环节 | 校验 | 证据 |
|---|---|---|
| BootROM→stub | BootROM 语义，非本映像 | — |
| stub→uImage | 仅 magic `0x27051956` + LZMA 结构 | `0x9f000880 bne`；无 CRC 表/函数 |
| U-Boot `bootm`（OpenWrt，实机路径） | 无（打印 `skipped`） | `FUN_80010598` 非 uImage 分支 |
| U-Boot `bootm`（uImage） | 头 CRC32；数据 CRC 仅 `verify_data=y` | `FUN_80010598/80022320` |
| 压缩后/装载后 | 无签名、无哈希 | 无 AES/SHA/MD5/`security` 字符串 |
| env | CRC32（仅完整性，无签名） | `FUN_800184e0` |
| flash 写 | 无回读校验（`cp` 直接编程） | `FUN_80012670/80017dc8` |

**`0x899a1bcd` DJI 内头**：`[确认]` 不出现在 mtd0/stub/U-Boot/内核分区中；它只存在于
`.encx` 包的 32 B 内头（`golden/FQ1702_MC02_v07.00.00.18_20211122.bin` `0x50`）：
`+0x00` 校验/长度字 `0x0000f916`、`+0x04` magic `0x899a1bcd`、`+0x08` 版本 1、
`+0x0c` 载荷总长 `0x00083fd4`、`+0x10` update.sh 长 `0x2c1`(705)、`+0x14` app 长
`0x83138`(536,888)、`+0x18` errno csv 长 `0xbdb`(3035)、`+0x1c` 0；`0x74` 起载荷
（update.sh 明文）。U-Boot 的 `bootm`/`iminfo` 只认 OpenWrt 与 uImage 头，
**不解析该内头**。`.encx` 的解密、`update.sh` 执行、`/tmp/file2.bin → /usr/bin/wifiapp`
拷贝与 appmd5 写入都在 Linux 侧由 `rm_deamon` 完成（loader 字符串 `0x982e`
`app_startup_address:%x`、`0x9868` `app_md5:`、`0x9504/0x9530` md5 流程；
`golden/update.sh` 为其载荷）。

**`app_startup_address` / `loader_param`**：`[确认]` U-Boot 无此字符串。来源在 rootfs：
`/etc/robomaster/config/loader_param`（40 B，现为 `0500000a 07000012 010000ff 00014815
00000000 80000000 + 16 B MD5`），由 `rm_deamon` 的 `loader_param_init`
（`FUN_00407e90/00407fb0`）从 `/etc/robomaster/config/app_param` 与版本/MD5 生成；
U-Boot 只负责把内核交给 Linux。

**`.encx`/AES**：`[确认]` U-Boot 无 AES/解密代码、不识别 `.encx` 头；加密包只在 Linux
用户态由 loader 处理。U-Boot 能引导的只有 flash 中已解密的 OpenWrt/uImage 明文。

### 6.2 恢复/控制台

- 触发：上电时 GPIO14 为低 `[确认]`（`0x8001c80c` 调 `FUN_800206a0`，非零进恢复）。
- 脚本（env `recovery`）：先 `sleep 600`；若仍按住，循环“亮 300 ms → `.` → 灭 300 ms
  → 600 ms，cnt++”，直到 `cnt=0xA`；结束后 `cnt≥0xA` 打印 10 s 上限并继续启动；
  `cnt≥3` 打印 `Starting U-Boot console...` 并 `setenv stop_boot 1`；`cnt<3`
  打印“按得不够久”并继续启动。
- 结果：3–9 s 松开 → `u-boot> ` 交互 shell（`FUN_80018d38`）；≥10 s 或 <3 s → `bootcmd`。
- 无口令、无 `bootdelay`；串口 `115200 8N1`。OLED 同步显示 `Recovery...`/`Initializing...`。
- 脚本缺失时打印 `recovery script is missing in env!` 后照常启动。

### 6.3 升级路径

- **U-Boot 脚本（名义路径）**：
  - `uboot_upg`：`ping $serverip` → `tftpb $loadaddr $uboot_name` →
    `itest.l $filesize <= 0x20000` → `erase 0x9F000000 +0x20000` →
    `cp.b $loadaddr 0x9F000000 0x20000`（固定拷 0x20000，文件短则把 RAM 残留也写进去）。
  - `fw_upg`：`ping` → `tftpb $loadaddr firmware.bin` → `erase 0x9F030000 +$filesize` →
    `cp.b $loadaddr 0x9F030000 $filesize`（**无大小上限/分区边界检查**）。
- **阻断点**：`ping`/`tftpb` 不在命令表、无网络驱动；脚本执行到第一条即
  `[推断]` 报 `unknown command 'ping'`，`if ping ...; then` 取假 → 打印
  `$serverip is not reachable!`。`tftpb` 用的 `loadaddr`/`bootfile`/`serverip=192.168.1.2`
  因此目前均为“死配置”。
- **实际升级**：WiFi/USB 通道由 Linux `rm_deamon` 收 `.encx`，校验/解密后写 mtd2/mtd3；
  必要时 app 侧 `update.sh` 自替换。`ncport=6666` 在 U-Boot、loader、wifiapp 的字面量中
  均未出现，`[推断]` 是 RMTool/升级协议的约定值。
- **边界风险**：`fw_upg` 的 `filesize` 直进 `erase`/`cp.b`；`uboot_upg` 不验头、不验最小长度；
  `saveenv` 一次可写满 64 KiB；控制台里 `erase`/`cp.b` 可擦写任意 flash 区（含 U-Boot 自身）。

### 6.4 MAC / ART

- `[确认]` MAC 读取地址为 `0x9f01fc00`（mtd0 最后一个 1 KiB 的起点，`lui 0x9f01; ori 0xfc00`，
  `FUN_800205c4`）；内容为 0xFF 时判定非法（首字节&3≠0）并用默认
  `00:03:7F:09:0B:AD`（`0x80026ac0`），随后 `setenv("ethaddr", ...)`。
- **不读 mtd4 ART**：`[确认]` 全映像无 `0x9f04xxxx` 常量；ART 的
  `60:60:1f:25:78:94`、`00:03:7f:11:2b:4e` 只供内核/ath9k（且 dmesg 报 eeprom MAC
  `11:22:33:44:55:66` 非法、随机 MAC）。
- 时钟档 magic “PLLs”（`0x504c4c73`）也在同一保留区 `0x9f01ffe0`，当前为 0xFF（无档）。

---

## 7. 仿真需求（QEMU 或自写解释器）

必做（按启动顺序）：

1. **CPU/CP0**：MIPS32r2 大端、kseg0/kseg1 直映射；实现 Status/Config/Count/Compare/
   Cause/EPC/Tag*/Cache 指令（cache 操作可空实现）；`Config K0=2/3` 需接受。
2. **复位入口**：从 `0x9f000000` 取指（不是 0xbfc00000 的 BootROM 模型）。
3. **SPI flash**：16 MiB 只读映射窗口 `0x9f000000–0x9fffffff`（物理 `0x1f000000`），
   低位按 16 MiB 重复；SPI 控制器寄存器 `0xbf000000`（CTRL/ADDR/CMD/RDATA）——
   JEDEC ID 返回 GD25Q128 类值，SFDP 可返回失败，擦/编程改后备存储；
   同时必须允许 CPU 直接读映射区（stub 解压源与 `bootm` 都这么读）。
4. **RAM**：物理 `0x0` 起，kseg0 `0x80000000`/kseg1 `0xa0000000` 别名；建议 64 MiB 并可
   回绕（覆盖 `0xbd007000` 栈）；RAM 探测（每 8 MiB 写读）要按大小别名。
5. **GPIO `0x18040000`**：OE=`0x00`（**1=输入、0=输出**）、IN=`0x04`、OUT=`0x08`、
   SET=`0x0c`、CLEAR=`0x10`、FUNC=`0x28/0x6c`、OUT_FUNC=`0x2c–0x44`（每字节一个引脚的
   功能号）；IN bit14 上拉=1（可交互/脚本置 0 模拟按键）；OUT bit11–13（LED，低亮）；
   GPIO10 在功能号 `0x18` 时接 UART0_TX（可把 OUT 直通 UART 或忽略）；GPIO0–3
   （OLED SDA/SCL/DC/RESET）可只记录。
6. **UART0 `0x18020000`**：16550 兼容（THR/RBR `0x0`、IER/DLL `0x4`、IIR/FCR `0x8`、
   LCR `0xc`、LSR `0x14`，THR 空 bit5）；输出字节转发到终端。
7. **DDR/PLL/RESET/SRIF**：`0x18000000`、`0x18050000`、`0x18107000`、`0x18116000`、
   `0x18060000` 接受写入；复位原因 `0xb8060090=0`，看门狗 `0xb8060008`，RESET
   `0xb806001c` 写 `0x01010000` 即复位。
8. **LZMA**：stub 与 U-Boot 都自带解码器，无需外部库；但内存/栈要真实可写。
9. **初始参数**：stub 会把 `a0=RAM 字节数` 交给 U-Boot，搬运基址由它决定；模拟器给的
   RAM 大小必须与探测一致，否则搬运地址错。

可以缺省：PCIe、WMAC、以太网、USB、NAND。若要做全系统，OLED 需 128×64 SSD1306 类
页寻址模型（`0xb0–0xb7` 页 + 0x40/0x00 列），否则只丢显示。

---

## 8. 证据附录

### A.1 stub 关键代码

```
9f000000  100000ff  beq $0,$0,0x9f000400    ; 复位向量 0
9f000400  mtc0 $0,$0 ...                     ; 0x400-0x4b8 CP0 清零，Status=0x10000004
9f0004b8  04110002  bal 0x9f0004c4           ; 链接 ra=0x4c0（其字=0x9f002fb0 表基）
9f0004c4  03e0e021  move gp,ra
9f0004c8  8fe90000  lw t1,0(ra)               ; gp=表
9f0004d0  8f8f0008  lw t7,8(gp)               ; 0x9f001ea0 GPIO
9f0004dc  8f99000c  lw t9,0xc(gp)              ; 0x9f001fb0 DDR/PLL
9f0004e8  8f880010  lw t0,0x10(gp); addiu 0x4f8; jr t0
9f0004f8  lw t9,0x14(gp); jalr                 ; 0x9f002730 缓存失效
9f00050c  lw t7,0xb8060090; andi 0xf; bne ...  ; 复位原因→Config K0=2/3
9f000530  lw t9,0x18(gp); jalr                 ; 0x9f002a60 缓存填充
9f000540  ori t0,0xbd00,0x7000; move sp,t0
9f000548  lw t9,0x1c(gp); jr t9                ; 0x9f0006b4
9f000870  lui v0,0x2705; ori 0x1956; lw v1,0x18(sp); bne v1,v0,0x9f0008d4
9f000888  ... lw a1,0x24(sp); lw a2,0x28(sp); bal 0x9f0009a0
9f0008b4  lw a0,0x10(k0); lw t9,0x28(sp); jalr t9  ; ep=0x80010000
```

### A.2 向量表摘录

| 偏移 | 目标 | 说明 |
|---|---|---|
| `0x000`、`0x008` | `0x9f000400` | 复位/NMI → CP0 初始化 |
| `0x010` 起其余全部表项（下述 4 项除外） | `0x9f000618` | 通用异常/保留 → 自旋 |
| `0x200` | `0x9f00061c`，延迟 `li k0,0x200` | 中断向量记录号后自旋 |
| `0x280` | `0x9f00061c`，延迟 `li k0,0x280` | 同上 |
| `0x300` | `0x9f00061c`，延迟 `li k0,0x300` | 同上 |
| `0x380` | `0x9f00061c`，延迟 `li k0,0x380` | 同上 |

### A.3 U-Boot main_loop 按键判定与恢复

```
8001c7c4  bal 0x800134dc            ; getenv("bootcmd")
8001c7d4  bne v0,zero,0x8001c7f4
8001c7e4  bal 0x80013484            ; 缺失则 setenv("bootcmd","bootm 0x9F030000")
8001c80c  bal 0x800206a0            ; 读 GPIO14，低=1
8001c818  beq v0,zero,0x8001c9fc    ; 未按→跳过恢复
8001c8f4  setenv("stop_boot",NULL); setenv("cnt",NULL)
8001c92c  a0 = "run recovery"; bal 0x8001c1f8
8001c94c  bal 0x800134dc            ; getenv("stop_boot")
8001c958  beq v0,zero,0x8001c9e0    ; 空→bootcmd
... 非空且 atoi≠0 → 进 hush，跳过 bootcmd
```

`FUN_800206a0`：`lw v0,0xb8040004; xor 0x4000; and 0x7fff; srl 0xe`。
`button`=`0x80012894` 返回该值取反（0=按下=真）。

### A.4 命令表原始数据（节选）

```
8002aee8: 80026ea0 00000002 00000001 80010a5c 80026ea8 80026ec0   iminfo
8002af18: 80026f24 00000002 00000001 80010c98 80026f2c 80026f50   bootm
8002af60: 80027284 00000003 00000001 80011438 8002728c 800272a0   erase
8002b020: 800278cc 00000001 00000001 80012904 800278d4 ...        ledoff
8002b068: 800278a0 00000001 00000001 80012894 ...                  button
8002b0f8: 80027c70 00000004 00000000 80013bb0 ...                  itest
8002b218: 80028f24 00000001 00000001 8001624c ...                  version
```

起止字：`8002ad14: 8002aee8`，`8002ad18: 8002b248`。

### A.5 关键字符串与地址（VA）

| VA | 串 |
|---|---|
| `0x80025bc0` | `U-Boot 1.1.4-5e61c857-clean` |
| `0x80026b64` | `Firmware version:` |
| `0x80026c34` | `bootcmd` |
| `0x80026c3c` | `Header CRC...` / `0x80026c4c ERROR` / `0x80026c54 OK!` / `0x80026c5c skipped` |
| `0x80026dbc` | `Data CRC...` |
| `0x80026de4` | `verify_data` |
| `0x8002947c` | `bootm 0x9F030000` |
| `0x80029490` | `stop_boot` |
| `0x8002949c` | `Recovery...` |
| `0x800294a8` | `cnt` |
| `0x800294f8` | `recovery`（getenv） |
| `0x8002962c` | `lsdk_kernel` |
| `0x80029a40` | 默认 env 起 |
| `0x80026ac0` | 默认 ethaddr 6 B `00 03 7f 09 0b ad` |
| `0x8002a0f0` | 初值 `0x9f020000`（env 存储指针） |
| `0x80029290` | hush 元字符表 `;$&\|`；提示符 `0x800291b0 u-boot> ` |
| `0x80028f60` | `silent` |

### A.6 校验/实验记录

- uImage 头 CRC32（`0x3040` 清零）：`0x54046565`，匹配。
- uImage 数据 CRC32（`0x307c` 起 41263 B，含 LZMA 头）：`0x86214a40`，匹配。
- `lzma -dc`/Python `lzma.FORMAT_ALONE` 解出 111,176 B，与 `uboot.bin` sha256 一致。
- `AEs1`：lzma 文件偏移 28,502；改为 `XXXX`/`00000000` 均 `Corrupt input data`。
- mtd1 CRC：存储 `0x95cc4bbe`，对 `+4` 起 0xfffc 计算一致。
- 内核头：magic `0x01000000`，`0x12340002` 为 hardware ID；`0x10fe00` LZMA 解出
  3,139,460 B；`+0x4c` 20 B 哈希未被 U-Boot 使用。
- 命令表解析脚本（本次分析用 Python，只读）：见 §A.4 数据即可复现。
- Ghidra 工程：`analysis/ghidra_proj/RM_Uboot`、`RM_UbootStub`；导出 C：
  `analysis/uboot/out/`、`out_stub/`；反汇编脚本 `analysis/uboot/scripts/DisasmFull.java`。

### A.7 本文新增产物

`analysis/uboot/` 下：`README.md`（本文）、`stub_decomp.txt`、`stub_disasm.txt`、
`stub_main.txt`、`boot_bootstrap.txt`、`cmd_misc.txt`、`gpio_cmds.txt`、
`uboot_entry_disasm.txt`、`strrefs.txt`、`out/`、`out_stub/`、`scripts/`。
未改动 `uboot.bin`、任何 `device_flash/` 原文件。
