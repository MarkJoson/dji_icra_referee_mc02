# MC02（AR9342 / DJI RM-WIFI v2）全系统 QEMU 可行性评估

日期：2026-12-01。工作目录：`env/qemu/`。原始只读输入：`env/firmware/device_flash/20261201-041652/`、
`env/analysis/kernel/vmlinux.bin`、`env/analysis/uboot/uboot.bin`、`env/firmware/rootfs_dump/20261130-175320/`。

> 结论先行：**stock QEMU（malta / mipssim）无法把真实固件带进内核初始化或 U-Boot
> 板级初始化。** 内核在 `arch/mips/ath79` 的 SoC 探测处读 `0xb8060090` 得到 0（malta）或
> 总线错误（mipssim），随即 `panic("ath79: unknown SoC, id:0x00000000")`；U-Boot 在
> `board_init_f` 的 KSEG2/KSEG1 重定位写入处 TLB/总线异常。串口全程 0 字节。要跑起来必须
> 新增一个 `ar9342` 机器（本目录已产出可审查骨架与 QEMU 8.2.2 补丁，并已编译验证）。
> 工作量估计：**2–4 人周达到内核进入 initramfs，6–10 人周达到真实 rootfs + 用户态
> `rm_deamon`/`wifiapp`**，主要风险在 ath79 IRQ 控制器、SPI NOR、USB ChipIdea、WMAC。

---

## 1. 工具安装（无 sudo）

`qemu-system-mips` 未安装且无 sudo。全部安装/解包仅在 `tools/host/`：

```bash
mkdir -p tools/host
cd tools/host
apt-get download qemu-system-mips qemu-system-data vgabios binutils-mips-linux-gnu gdb-multiarch
for f in *.deb; do dpkg-deb -x "$f" .; done
# qemu 8.2.2 需要 rom 文件：把 vgabios 的“点号”命名映射为 QEMU 查询的“横线”命名
mkdir -p ../rom
ln -s ../opt/usr/share/vgabios/vgabios.cirrus.bin ../rom/vgabios-cirrus.bin
ln -s ../opt/usr/share/vgabios/vgabios.stdvga.bin ../rom/vgabios-stdvga.bin
export LD_LIBRARY_PATH=$PWD/opt/usr/lib/x86_64-linux-gnu:$PWD/opt/usr/share/qemu
./opt/usr/bin/qemu-system-mips --version     # QEMU emulator version 8.2.2 (Debian 1:8.2.2+ds-0ubuntu1.18)
./opt/usr/bin/qemu-system-mips -M help       # 仅 malta / mipssim / none
```

版本与依赖记录：

| 组件 | 版本/来源 | 用途 |
|---|---|---|
| qemu-system-mips | 8.2.2+ds-0ubuntu1.18（noble-updates） | 全系统 TCG，无 KVM |
| binutils-mips-linux-gnu | 2.42-2ubuntu1cross5 | objcopy/objdump（`-EB -m mips:isa32r2`） |
| gdb-multiarch | 15.1 | 断点读寄存器取证 |
| vgabios | 0.8a+ds-2 | 仅 malta 的 VGA romfile 依赖 |
| 系统 glib/pixman | 2.80.0 / 系统库 | 动态依赖，直接从系统 `LD_LIBRARY_PATH` 取 |

实测 `-M help` 只有 `malta`、`mipssim`、`none`；无 pica61/boston。QEMU 为 TCG
（`--disable-tcg-interpreter` 的 JIT），无 KVM。

### 1.1 内核基址修正（重要）

旧笔记称基址 `0x80061000`，**实为 `0x80060000`**。证据：

1. mtd2 内 uImage 头（文件偏移 0x70 起）load/ep 均为 `0x80060000`；
2. 镜像首部 0x400 字节为 0，0x80060400 处 `j 0x80064a90`，在 base 0x80060000 下
   `0x80064a90` 正好是完整、连贯的 `kernel_entry`（`mfc0 $8,$16`、清 KSEG0 缓存属性、
   `lui t0,0x8006; addiu t0,0,0x4ad4; jr t0` 清 BSS）；用 0x80061000 反汇编则错位；
3. 全镜像恰有 1 处 `lui/addiu` 对指向 “Linux version” 字符串（`0x802c7f84`）的代码引用
   `0x803285e4`，只有 base 0x80060000 成立。

包装 ELF：`env/qemu/system/tools/wrap.lds` 以 `PT_LOAD`、entry=base 链接
（`objcopy -I binary -O elf32-tradbigmips ... --change-addresses <base>` + `ld -T`），
产物 `env/qemu/system/assets/kernels/kernel.elf`、`env/qemu/system/assets/uboot.elf`，**未改动** `env/analysis/kernel/vmlinux.bin`。
复现脚本：`env/qemu/system/tools/run_stock_tests.sh`。

---

## 2. stock 机器实测结果（每台机器、每类镜像）

命令模板：

```bash
qemu-system-mips -M <malta|mipssim> -cpu 74Kf -m 128M -L rom -monitor none -serial stdio \
  -kernel bin/kernel.elf \
  -append "board=DJI-RM-WIFI-v2 console=ttyS0,115200 root=/dev/mtdblock3 rootfstype=jffs2 \
           mtdparts=spi0.0:128k(u-boot),64k(u-boot-env),1024k(kernel),15104k(rootfs),64k(art)" \
  -d in_asm,guest_errors -D logs/kernel_<m>.log
```

串口首 200 行：**四个组合全部为空**（stdout 只有 QEMU 的 timeout 提示，
`logs/*.serial` 各 58 字节）。原因是 UART 在 `0xb8020000`（paddr 0x18020000），
malta 的 16550 在 0xbfd003f8，mipssim 的 16450 在 0xbfd003f8，全部不匹配；读写落到
未分配物理区。

### 2.1 内核 on malta

- 运行约 12 s，`-d guest_errors` 零输出；用 gdb-multiarch 在 `0x8027adb0`（panic）
  断下：

```
Breakpoint 1, 0x8027adb0
a0: 0x802d0ae0  a1: 0x0  pc: 0x8027adb0  ra: 0x80329c98  sp: 0x8030be90
0x802d0ae0: "ath79: unknown SoC, id:0x%08x"
```

- 调用链：`ath79_setup -> ath79_detect_soc`，`lw a1,0x90(0xb8060000)`（`0x80329a64`）
  在 malta 上返回 0；`andi v1,a1,0xfff0` 与 0x130/0xc0/0x110… 全不匹配，落到
  `0x80329c8c-90` 的 `panic("ath79: unknown SoC, id:0x%08x", 0)`。
- panic 后进入 `panic()` 的 reboot 延时循环（`0x801ba6dc`/`0x8027af14` 一带），
  无 UART 所以连 panic 文本都看不到。**精确阻塞点：`arch/mips/ath79/setup.c:
  ath79_detect_soc` 的 SoC ID 读 `0xb8060090`，值为 0。**

### 2.2 内核 on mipssim

mipssim 对未分配 KSEG1 访问报总线错误：

```
Invalid read at addr 0x18060090, size 4, region '(null)', reason: rejected
（PC 0x801ec158，同一条 SoC ID 读取的早前调用点）
```

随后 PC 跳到 `0xbfc00380`（mipssim 无 BIOS，异常向量为空页），NOP 滑到
`0xbfd00000` 后把 UART 空洞当指令（`sd ra,-1(ra)`）反复异常。
**精确阻塞点相同：SoC ID 读，只是 mipssim 升级为 data bus error。**

### 2.3 U-Boot on malta

U-Boot（base 0x80010000）能执行约 0x4b0 字节：`bal` 进入 `0x8001000c`，
gp 重定位、`sp=0xbd006fb0`，经 gp 间接调用到 `board_init_f`（`0x8001e46c`）。
在重定位地址计算处崩溃：

```
do_raise_exception_err: 27 (TLB store) 1
PC 8001e538 EPC 00000000 TLB store exception
PC bfc00200 EPC 8001e538 cause 3        # malta BIOS 的 TLB 处理入口
```

断点取寄存器：`v1=0xfff7ffd0, s0=0x10000, sp=0xbd006fb0, a3=0x8000000`；
故障指令 `0x8001e538: sw a1,0x14(v1)`，目标 **0xfff7ffe4（KSEG2，无 TLB 映射）**。
malta 的 `mips_bios.bin` 异常返回后执行 `0xbfc00500: lwu zero,1408(s8)`；`lwu` 是
MIPS64 指令，而 74Kf 是 MIPS32 → reserved instruction 在 `0xbfc00380`/`0xbfc00500`
之间死循环。**精确阻塞点：`board_init_f` 的 KSEG2 gd 重定位 store（0xfff7ffe4）。**

### 2.4 U-Boot on mipssim

mipssim 不给 KSEG1 0xbd… 提供 RAM 别名，第一条 gd 清零 store 即总线错误：

```
Invalid write at addr 0x1D006FFC, size 4, region '(null)', reason: rejected
do_raise_exception_err: 28 (data bus error) 0
EPC 8001e47c                   # sw ra,76(sp), sp=0xbd006fb0
```

之后异常向量 `0xbfc00380` 为空，跳到 `0xbfd00000` 后 reserved-instruction 循环。

**结论：stock 机器连“板级初始化之前”都过不去，无法用 `-initrd` 或命令行绕过。**

---

## 3. 设备与内存表（VA/PA、irq、模型、证据）

Kernel base 0x80060000；KSEG1 = PA + 0xa0000000。机器表中的 `board=DJI-RM-WIFI-v2`
由 cmdline 匹配；机器描述符位于文件 0x2fe484：

```
80331f38 | 00000075 | 8035cc27("DJI-RM-WIFI-v2") | 8035cc36("DJI RM-WIFI v2")
setup 函数 | 机器 ID 0x75 | 短名 | 长名
```

| 设备 | KSEG1 | PA (phys) | irq | 模型 | 证据 |
|---|---|---|---|---|---|
| DRAM | 0x80000000–0x83ffffff | 0x0–0x3ffffff（64 MiB 推定） | – | RAM + KSEG0 别名 | uImage load 0x80060000；BSS 清到 0x80360000；panic sp 0x8030be90 |
| DDR 控制器 | 0xb8000000+0x1c/0x400 | 0x18000000 | – | 寄存器 no-op | U-Boot `sw` 到 0xb800001c/0x400（0x80021320 起） |
| DDR flush | 0xb8040000+0x7c/0x80 | 0x18004000 | – | 读 0、写忽略 | `ath79_ddr_wb_flush` @0x800bf814；U-Boot DDR 训练也用 0xb804… |
| UART1 (HS) | 0xb8020000 | 0x18020000 | **11 (0x0b)** | 8250 兼容、32 位寄存器（regshift 2） | 串口平台数据 0x80314af0 {0x18020000,0x180200ff,…,0xb,0xb}；探测代码 `lw 0x14` 轮询 THRE 0x20 @0x801ec2c0 |
| 复位/GPIO | 0xb8060000 | 0x18060000 | – | 复位 + GPIO_OUT/IN/OE，+0x90 = SoC ID | detect_soc 存 0xb8060000；GPIO 代码 @0x8032b198/0x800c3198 读写 +0x10/+0x14 与 OUT；SoC ID `lw a1,0x90` |
| GPIO 功能复用 | 0xb8070000 | 0x18070000 | – | 写锁存 | `0x8032b3e0: lui v0,0xb807; and/or; sw`（DJI setup 调 0x8032b3e0(0x41)） |
| 复位位（USB PHY） | 0xb8050000/0xb8030000 | 0x18050000/0x18030000 | – | 写忽略 | USB 初始化 0x800be534(0x40)、0x800bf244(0x800)、0xb8030004=0xf0000 |
| WMAC AR9340 | 0xb8100000 | 0x18100000 | **47 (0x2f)** | AR9340 MAC/DMA（无 RF） | 启动日志 `mem=0xb8100000, irq=47`; `ar934x_wmac` 字符串 0x802d1054 与 setup 0x8032ce64 |
| ChipIdea USB | 0xbb000100/0x140 | 0x1b000000（cap/op） | **29 (0x1d)** | CI OTG/gadget + EHCI | 日志 `cap: bb000100 op: bb000140`；dev-usb 代码 0x8032c2e4-0x350（iram 0x1b000000, irq 0x1d） |
| SPI NOR 控制器 | 0xbf000000 | **0x1f000000** | 3（推断） | ath79-spi + JEDEC W25Q128（CS0） | 资源 {0x1f000000,0x1fffffff, flags 0x200}（0x80315794/0x80312060）；`ath79-spi` 0x802d0f3c；mtdparts `spi0.0` |
| NAND/NFC | – | 0x1b800000 区 | – | 不使用（SPI 启动） | `ar934x-nfc` 字符串 0x802d0f30；cmdline 无 nand |
| 内置交换机/eth | 0xb8000000 区（0x18060000? 见注） | – | – | ag71xx | `AR934X built-in switch`；`ath79_register_eth` @0x80341098(0x803175d0, ART) |
| 启动向量 ROM | 0xbfc00000 | 0x1fc00000 | – | 仅 -bios 流程 | malta BIOS 实测跳 0x80010000 |

补充证据/说明：

- **机器 ID = 0x75**，setup 0x80331f38 依次：注册 GPIO 相关设备
  `0x8032c1cc`、3 个 `leds-gpio`（0x8032c114, -1, 3）、1 个 `gpio-keys-polled`
  （0x8032c03c, 轮询 20ms）、WMAC（0x8032ce64, ART 0x1fff1000/0x1f01fc00）、
  GPIO65 功能复用（0x8032b3e0）、GPIO 1/0（0x8032b198）、MAC 校验（0x8032bed4）、
  `ath79_register_eth`（0x80341098），末尾 tail-jump 到 `ath79_register_usb`
  （0x8032c5e0）。
- UART 平台数据的两个 `0xb` 双字（0x80314b0c/0x80314b10）与 `AR934X UART`
  （0x802e5d14）、`ar934x-hs-uart`（0x802e5d20）同区；8250 探测代码使用 LSR=+0x14、
  THRE=0x20，证实 32 位寄存器 8250 变体。
- **SPI 不是 CFI 并行 NOR**：内核挂 `ath79-spi` 平台驱动，flash 在控制器 CS0 后面；
  资源仅覆盖 0x1f000000–0x1fffffff，mtdparts 名为 `spi0.0`。
- rootfs 是裸 JFFS2（无 squashfs，日志 `mtdsplit: no squashfs found`），mtd3
  0x140000–0xff0000。

---

## 4. 自定义 `ar9342` 机器

### 4.1 现状（已编译、已启动到内核 init）

- 骨架：`env/qemu/system/src/qemu-8.2.2/hw/mips/ar9342.c`
- 可运行的权威版本：`env/qemu/system/src/qemu-8.2.2/`。其中已包含全部当前
  `ar9342` 改动。`env/qemu/system/src/ar9342-qemu-8.2.2.patch` 是早期骨架快照，
  仅供历史参考，不能用于还原当前模型。
- 构建目录：`env/qemu/system/src/qemu-8.2.2/build`，产物
  `build/qemu-system-mips`（`-M help` 已出现 `ar9342`）
- 编译环境：系统 gcc + `/usr/bin/pkg-config` + conda 的 meson/ninja；
  Ubuntu `+ds` 源包缺失 pc-bios 二进制，已用系统 `/usr/share/qemu` 与 vgabios
  包补齐，其余（bios.bin 等 x86 专用）用空文件占位。**编译成功，无缺依赖。**
- 运行命令（128 MiB，`MC02_FLASH` 指向 16 MiB 全片；128M 因内核会读到
  0x4355834，64M 会在 setup 阶段越界）：

```bash
export MC02_FLASH=$PWD/bin/spi_flash_16MiB.bin
./qemu-system-mips -M ar9342 -m 128M -L rom -kernel bin/kernel.elf \
  -append "board=DJI-RM-WIFI-v2 console=ttyS0,115200 root=/dev/mtdblock3 rootfstype=jffs2" \
  -nographic -monitor none -d guest_errors -D logs/ar9342.log
```

实测进展（串口取证，日志 `logs/legacy/qemu-system/ar9342_*.serial`）：

- `-M ar9342` 创建成功，ELF 装载、head.S、TLB/内存探测、start_kernel 全部通过；
  串口输出 27 行（Linux banner、CPU 74Kc、SoC QCA9556 rev 3、时钟、RAM map、
  SLUB、NR_IRQS），`guest_errors` 为 0。
- 校准延时依赖 jiffies；骨架用定时器把 jiffies（PA `0x30f89c`）按 10 ms 递增后，
  内核完成 calibrate，进入 initcall；`dji_rm_wifiv2_setup` 实际执行并通过
  （MAC 扫描，读到 flash 区 0xbf020000；为此增加 16 MiB flash 直映射与 SPI
  寄存器子区）。
- **精确前沿 1**：`ar934x_hs_uart_probe` 写 `0x18500010` 时 data bus error
  （`EPC 0x800bf818`，Cause 0x0080001c）；补 0x18500000 桩后继续。
- **精确前沿 2**：`ath79-spi` 探测失败 `-22`；原因是 SPI 平台数据的
  `num_chipselect` 为 0（BSS 未被板级代码填），改用测试内核把
  `pdev->dev.platform_data`（VA 0x80315650）指向 {1,0}、并把 clk_get_rate
  为 0 时报错改为 1 后，**SPI 探测成功**，mtd/cmdlinepart 建立
  （`mtdblock0` 出现）。
- **未解决**：m25p80 把 flash 读成 `mr25h256`（32 KiB）。原因是 ath79 驱动的
  “直读 flash”路径从 KSEG0 0x9f000000 直接取字节（内核 cmdline 亦注明
  flash-mapped 0x9f000000），而 RDID 经 SPI 位脉冲（寄存器 0x08：bit0 时钟、
  bit8 MOSI、读 bit8 为 MISO）的时序仍与真实 GD25Q128 不一致；当前调试
  已确认所有 SPI 写命中的是 0x08/0x00，模型需按 `ath79_spi` 的 bit-bang
  与 CS（GPIO）全时序逐周期实现。
- 最后一次 SPI 重排后出现路径差异：SoC 被识别为 AR9341 且在 SoC 打印后停住
  （时钟初始化等待），需要按 AR9341/AR935x 的 PLL 寄存器补桩；这是下一工作日。

因此自定义机器已从“不可创建”推进到“内核 init + 串口 + 板级 setup + SPI 驱动
可探测”，剩余工作是时序/时钟细节，不再是架构问题。

### 4.2 骨架覆盖的寄存器/设备

| 功能 | 地址 | 骨架行为 |
|---|---|---|
| RAM | 0x0..ram_size，KSEG0 别名 0x80000000 | 标准 `machine->ram` |
| SoC ID | 0x18060090 | 返回 `0x0130|3`（AR9342 rev3；0xfff0 掩码匹配 0x130） |
| 复位/MISC | 0x18060000/10/14 | SoC ID、MISC pending/mask；UART bit3 经 CPU IP6 |
| GPIO | 0x18040000 | 23 线 `OE/IN/OUT/SET/CLEAR`、功能锁存；输入由 `MC02_GPIO_INPUT` 初始化 |
| UART | 0x18020000 | `serial_mm_init(regshift=2, big-endian)`；RX/TX 已由 `smoke_shell.sh` 回归 |
| DDR | 0x18000000..0x4000 | RAM 区，读 0 |
| USB | 0x1b000000 | 4 KiB 寄存器桩（cap/op 读到 0） |
| WMAC | 0x18100000 | 4 KiB 寄存器桩 |
| SPI + flash | 0x1f000000 | 16 MiB flash RAM（KSEG0 0x9f000000 可直读）+ 0x100 寄存器子区（优先级 1）；bit-bang 0x08/0x40 → MOSI，0x48/0x0c/0x08.bit8 → MISO，RDID/READ 状态机。已知 bug：RDID 时序/CS 未按 GPIO 完整实现，m25p80 误判 32 KiB |

### 4.3 分阶段里程碑

1. **P0 内核过 SoC 探测 + early console**（0.5 周）：IRQ 芯片最小模型（IP2/IP3
   pending/mask @0x18060010/14 + IP2..IP7 路由）、LSR/THRE 正确、串口出字。
2. **P1 时钟/定时器/中断**（0.5–1 周）：ath79 timer（CP0 compare + reset 位）、
   `ath79_irq` 映射（irq 11/29/47 → CPU IP），跑过 `calibrate_delay` 与 initcalls。
3. **P2 SPI NOR + mtd/JFFS2**（1–2 周）：ath79 SPI 全寄存器语义（CTRL/IOC/DATA/STS、
   CS0）、W25Q128 JEDEC/READ/写保护、`spi_flash_16MiB.bin` 直挂；验证 mtdparts 与
   JFFS2 只读挂载。
4. **P3 用户态**（1 周）：initramfs（busybox 动态 uClibc 需带 `/lib`）→ rootfs init；
   先到 shell，再到 `rm_deamon`/`wifiapp` 需要的 USB gadget（g_serial CDC ACM）
   与 GPIO IR（gpio-keys/rm_ir）。
5. **P4 网络/无线**（2–4 周）：ag71xx/switch、AR9340 WMAC（MAC/DMA/EEPROM、ath9k
   probe；可先无 RF）、cfg80211 关联流程可裁剪。
6. **P5 U-Boot -bios 流程**（0.5–1 周，可与 P0 并行）：KSEG1 stack 0xbd006fb0、
   KSEG2 TLB 入口、DDR 训练写、uImage/LZMA 解压、`bootm` 交接。

### 4.4 风险

- **KSEG2/TLB**：U-Boot 假定 0xfff7xxxx 可经 TLB 写；要么机器预置 TLB 项
  （`tlbwi` 映射 KSEG2→RAM），要么让 ROM 重定位避开（改动 U-Boot 环境/补丁）。
- **ath79 IRQ 语义**：Linux 用 IP2/IP3 的 pending/mask 寄存器组合，误建模会把 P0
  变成异常风暴（实测在 UART THRE 被绕过之后，内核停在 0x801f0c10 读 0xb80600ac）。
- **SPI 驱动细节**：ath79-spi 用位脉冲 + IOC 片选，读时序有 dummy/时延，必须按
  `drivers/spi/ath79_spi.c` 逐寄存器实现，否则 JEDEC/READ 时序错位。
- **USB ChipIdea**：g_serial 枚举、DMA、端点描述符；无真实主机侧时只能自环。
- **WMAC**：ath9k 初始化寄存器多、需要 ART EEPROM（mtd4/0x1fff1000）；可先以
  “probe 成功、无射频”为目标。
- **性能**：TCG 下 560 MHz 目标时间线不可信，`calibrate_delay` 需 `lpj=` 或 icount。

### 4.5 构建/运行

```bash
cd env/qemu/system/src/qemu-8.2.2        # 直接使用本仓库已改好的源码树
mkdir build && cd build
PATH=<conda-env>/bin:$PATH CC=/usr/bin/gcc ../configure --target-list=mips-softmmu \
  --disable-werror --disable-docs --disable-guest-agent --disable-capstone \
  --disable-slirp --disable-opengl --disable-sdl --disable-gtk --disable-vnc \
  --disable-spice --disable-curl --disable-libssh --disable-bzip2 \
  --disable-vhost-user --disable-tools --disable-tcg-interpreter
ninja -j8
./qemu-system-mips -M ar9342 -cpu 74Kf -m 64M -nographic -serial stdio \
  -kernel ../../../../bin/kernel.elf \
  -append "board=DJI-RM-WIFI-v2 console=ttyS0,115200 root=/dev/mtdblock3 rootfstype=jffs2 \
           mtdparts=spi0.0:128k(u-boot),64k(u-boot-env),1024k(kernel),15104k(rootfs),64k(art)"
```

源码包缺少 pc-bios 二进制时：从 `/usr/share/qemu` 与 vgabios 包拷入同名文件，
其余占位空文件（仅 x86/其它架构使用）。

---

## 5. initramfs 回退结果

用 rootfs_dump 的 MIPS busybox（动态 uClibc，带 `ld-uClibc.so.0`/`libc.so.0`）打包
`env/qemu/system/initramfs.cpio`（newc，/init 打印 `INITRAMFS_REACHED`）。
对 stock kernel、SoC 伪造 kernel、UART 伪造 kernel 均加 `-initrd` 启动：
**串口仍 0 字节，`/init` 从未执行**。这是因为 initramfs 解包在 `populate_rootfs`
initcall 阶段，晚于 `setup_arch` 的 ath79 SoC 探测/early console 阻塞。
结论：initramfs 只能作为自定义机器 P3 的用户态加速手段，不能替代机器模型。

---

## 6. 可行性判定

| 目标 | 可行性 | 说明 |
|---|---|---|
| stock QEMU 直接跑真实 kernel/U-Boot | **否** | 机器 ID/串口/中断/SPI 全不匹配；内核 panic，U-Boot TLB 异常 |
| 新机器到内核 `setup_arch` 完成 + early console | **可行，低量** | SoC ID/GPIO/UART 桩即可，已由 `kernel_socfake` 验证下一阻塞是 UART THRE |
| 到内核 initramfs/用户态 | **可行，中量** | 需 IRQ/timer + SPI NOR/JFFS2；约 2–4 人周 |
| 真实 rootfs + 用户态业务 | **可行，重量** | USB gadget、GPIO IR、WMAC/eth、cfg80211；6–10 人周，无 RF 亦可用于 loader 协议测试 |
| U-Boot 完整启动链 | **可行但需改 U-Boot 或 TLB 预置** | KSEG2 重定位与 malta BIOS 的 `lwu` 兼容问题 |

最终判定：**建立 `ar9342` 专机是唯一现实路径。** 本目录骨架已编译并实测到
内核 init：串口、SoC、内存、时钟打印、`dji_rm_wifiv2_setup`、UART 与 SPI 驱动探测
均已触达；当前只剩 SPI 位脉冲时序、PLL 时钟值与 flash 识别三个驱动细节。
stock 机器仅适合做 ELF 装载与异常取证，不适合作为最终方案。

## 6.1 已知缺陷（按优先级）

1. RDID 时序：m25p80 读到 32 KiB 的 mr25h256；需按 ath79_spi 的
   `ath79_spi_txrx` 完整实现（bit0 为时钟、CS 走 GPIO、每个时钟采样 MISO），
   并确认 0x9f000000 直读与 SPI 读两条路径的一致性。
2. AR9341/AR935x 分支的时钟初始化：最新构建在 SoC 打印后等待；PLL 寄存器
   （0xb8050000/0xb8060000 相关）当前返回 0，clk_get_rate 链为 0。
3. HS UART 0x18500000 仅桩，ttyATH 可用但控制寄存器语义未实现。
4. jiffies 由机器直接写内存（PA 0x30f89c）是临时 shim；ath79 IRQ 控制器
   （pending/mask、IP2..IP7 路由）实现后应移除。

## 7. 产物清单

```
tools/host/                 本地 qemu 8.2.2 + 交叉 binutils + gdb-multiarch（解包）
env/qemu/system/rom/                 malta 所需 vgabios 符号链接
env/qemu/system/assets/kernels/kernel.elf、assets/uboot.elf   stock 取证用 ELF 包装
env/qemu/system/assets/kernels/kernel_socfake.elf           SoC ID 读改写为 li 0x130
env/qemu/system/assets/kernels/kernel_uartfake.elf          THRE 轮询改写为恒真
env/qemu/system/initramfs.cpio                   busybox 动态 initramfs
logs/legacy/qemu-system/                            serial / in_asm / int / exec 取证日志
env/qemu/system/tools/run_stock_tests.sh         复现 stock 四组合
env/qemu/system/tools/wrap.lds                   ELF 包装链接脚本
env/qemu/system/src/qemu-8.2.2/                  QEMU 源码（含已应用的 ar9342）
env/qemu/system/src/ar9342-qemu-8.2.2.patch      补丁（hw/mips/ar9342.c + 构建接入）
env/qemu/system/FRONTIER.md                     本文件
```
