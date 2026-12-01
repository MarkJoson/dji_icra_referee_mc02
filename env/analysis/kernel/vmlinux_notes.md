# RoboMaster MC02（DJI RM-WIFI v2）内核修改与板级支持笔记

- 对象：`analysis/kernel/vmlinux.bin`（3,139,460 B，SHA/MD5 见下），Linux 3.10.49，MIPS 74Kc，机器 “DJI RM-WIFI v2”，AR9342 rev3，OpenWrt r48549，kamin@ubuntu 2019-01-10。
- 方法：原始二进制字符串/指针/指令扫描、objdump 反汇编、Ghidra 12.2 全量导入并由 kallsyms 还原符号名；只读原始文件，产物仅写入 `analysis/kernel/`。
- 关联产物：`analysis/kernel/vmlinux_out/`（9059 个函数的反编译与 index）、`analysis/kernel/excerpts/`（报告引用的关键反编译/脚本副本）、`analysis/kernel/ci_hdrc_out/`（ci_hdrc 补丁反编译日志）。
- **基址更正（重要）**：任务给的 `0x80061000` 差 0x1000。实际链接/装载基址为 **0x80060000**。证据：
  - mtd2 的 OpenWrt/DJI 头（文件 0x74/0x78）以大端写入 load=`0x80060000`、entry=`0x80060000`；
  - “Linux version 3.10.49” 位于文件 0x267f84，`start_kernel` 中 `lui a1,0x802c; addiu a1,a1,0x7f84`（VA 0x803275e4/0x803275e8）正好得到 0x802c7f84；
  - kallsyms 符号 `__image_cmdline`=0x80060410 与镜像内 CMDLINE 块一致。
  - 本次 Ghidra 工程 `RM_Vmlinux` 已用 0x80060000 导入；下文 VA 均按 0x80060000。VA→文件偏移 = VA − 0x80060000。
- 证据等级：**[确认]** 有字符串/指令/符号/设备日志直接支撑；**[强推断]** 结构/调用链清楚但个别字段靠布局推断；**[推断]** 仅从相邻证据推断。
- 只读原始文件 md5：`d1ebb43d8d54c41f8c519c9eb4ee9679`。

## 0. 结论摘要

1. 该内核以 OpenWrt ar71xx 为基础，新增/改建了一条 DJI 板级链：镜像内嵌 `CMDLINE:board=DJI-RM-WIFI-v2 console=ttyS0,115200`、`board=` 早参处理器、147 项机器表、自定义机器类型 **0x75** 与 `dji_rm_wifiv2_setup`（VA 0x8033201c）。
2. DJI 板是 **WiFi-only**：setup 明确打印 `@@ del eth0`，不注册 ag71xx/MDIO；只注册 USB（按 strap 选 host/gadget）、SPI flash（`m25p80`+`cmdlinepart`）与 WMAC。WMAC 校准数据直接取自 **SPI flash 物理 0x1fff1000 = ART 分区 +0x1000**；MAC 缓冲先用 `get_random_bytes` 预置后 2 字节，若 U-Boot 环境存在 `macaddr=` 则由 `sscanf` 覆盖全部 6 字节（缺失时保留随机尾部）。
3. `host_mode` 由复位/strap 寄存器 `0x180600b0` 的 bit7 反相得到；内核 USB 注册（`ar9xxx_ci_usb_setup`，0x8032c4c0）与用户态 `rm_debugfs.ko`、`/etc/robomaster/bin/rm_init.sh` 共用该位：0=USB 设备（ci_hdrc gadget + rm_deamon + OLED/ATSHA/IR），1=USB 主机（EHCI + cdc-acm/usb-storage/asix + `nart.out` RF 测试）。
4. 内核强制追加 `mtdparts=spi0.0:...` 与 `root=/dev/mtdblock3` 默认命令行；MTD 层含 OpenWrt 的 rootfs/rootfs_data 与 firmware 拆分补丁。
5. 内建 `ath79_wdt`（misc `watchdog`，寄存器 0x18060008，默认 15 s，nowayout 选项）；重启写复位 bit24 后自旋。
6. 没有 IKCONFIG；KALLSYMS 可用（12096 个函数符号、绝对地址、无 KALLSYMS_ALL）。RM 私有字符串几乎都在 rootfs 模块（`rm_debugfs/rm_oled/rm_atsha204a/rm_ir/g_serial`），内核本身没有 `rm_*`/`RoboMaster`/`MC02` 字样。
7. 全系统模拟器必须精确建模 AR9342 存储映射、SPI flash 与 ART 内容、复位/strap、GPIO、UART、ChipIdea UDC、WMAC/ath9k 校准路径、WDT 和 MIPS 74Kc CPU；并保留上述机器表/命令行行为，否则 `board=` 选择、WMAC 校准、USB 角色和 root 挂载都会走偏。

## 1. 镜像格式与启动入口 [确认]

- mtd2 文件头（相对 mtd2 0）：`01 00 00 00 "OpenWrt" ... r48549`，为 OpenWrt/DJI 自定义 LZMA 头；0x74/0x78 为大端 load/entry `0x80060000`；0x7c 为头字段 `0x00f80000`；0x80/0x84 分别为内核数据偏移 `0x200` 与 LZMA 长度 `0x10fe00`（1,113,600 B，与提取命令一致）。
- 解压后镜像入口 `_start` 0x80060000：前 0x400 字节为 NOP 雪橇；0x80060400 为 `j 0x80064a90`（跳过命令行块），0x80060404 `nop`；0x80060408 起为 `CMDLINE:board=DJI-RM-WIFI-v2 console=ttyS0,115200\0`；0x80060410 = 内核符号 `__image_cmdline`（kallsyms 0x80060410）。0x80064a90 为 `kernel_entry`（清 BSS、设 gp/sp 后进 0x80327584 `start_kernel`）。
- 证据：文件 0x400–0x41f 反汇编（`080192a4` = j 0x80064a90）；0x8006040c–0x8006042f ASCII；kallsyms 名 `__image_cmdline`→0x80060410；0x80064a90 处 `mfc0/mtc0` 启动序列。

## 2. 物理/虚拟内存映射（平台相关）

KSEG0=0x80000000 起（缓存），KSEG1=0xA0000000 起（非缓存）。内核全部绝对地址按 0x80060000 链接。

| 物理 | 内核 KSEG 访问 | 用途 | 证据/等级 |
|---|---|---|---|
| 0x00000000 起 | 0x80000000 起 | DDR/RAM；内核 phys 0x60000–0x327000，free 至 0x360000 | `setup_arch` 调 `arch_mem_addpart(0x60000,0x327000,1)`、`(0x327000,0x360000,4)`（0x80334b38，VA 0x80334be4 处 jal 0x80334ad0；日志 `Freeing ... (80327000 - 80360000)`）[确认]；容量由 `detect_memory_region(0,0x200000,0x8000000)` 探测（0x803349d4），具体 32/64 MiB 未定 [推断] |
| 0x18000000 | 0xb8000000 | DDR 控制器 | `plat_mem_setup` 0x80329a28 写 `_DAT_80382178=0xb8000000` [确认] |
| 0x18020000 | 0xb8020000 | UART（serial8250/AR934X） | serial8250 pdata +0x18 = 0x18020000（文件 0x2b57b8），设备名 `serial8250` 0x802d0d44 [确认] |
| 0x18040000 | 0xb8040000 | GPIO 控制器（ath79 gpio chip） | `ath79_gpio_init` 0x8032a938 写 `_DAT_8038219c=&DAT_b8040000` [确认] |
| 0x18050000 | 0xb8050000 | PLL/时钟 | `plat_mem_setup` 写 `_DAT_80382244=0xb8050000`；`ath79_clocks_init` 0x8032a14c 读取 [确认] |
| 0x18060000 | 0xb8060000 | 复位/strap；strap 0x180600b0 bit7=host_mode、bit4=参考时钟选择；0x18060008–0xf 为 WDT | `plat_mem_setup` 写 `_DAT_8038224c=0xb8060000`；`ath79_register_wdt` 资源 0x18060008–0x1806000f；`ar9xxx_ci_usb_setup` 读 +0xb0；`ath79_clocks_init` 读 +0xb0 bit4 [确认] |
| 0x18070000 | 0xb8070000 | AR934x ETH_CFG/USB 复位相关寄存器 | `ath79_setup_ar934x_eth_cfg` 0x8032b3e0 直接读写 0xb8070000；USB 序列用 `ath79_device_reset_set/clear` [确认] |
| 0x18100000–0x1811ffff | 0xb8100000 起 | WMAC 寄存器 | `ath79_register_wmac` 0x8032ce64 设 0x18100000/0x1811ffff；日志 `mem=0xb8100000, irq=47` [确认] |
| 0x19000000 | 0xb9000000 | ag71xx 以太网（DJI 未注册） | `ath79_register_eth` 0x8032b424 的 SoC 分支 [确认] |
| 0x1b000000–0x1b0001ff | 0xbb000000 | ChipIdea UDC/EHCI 资源 | `ar9xxx_ci_usb_setup`/`ath79_register_usb` 注册资源 0x1b000000 大小 0x200，IRQ 3；日志 cap `bb000100` op `bb000140`；EHCI 路径 0x1b000000 大小 0x1000 [确认] |
| 0x1f000000–0x1fffffff | 0x9f000000（U-Boot）/0xbf000000（内核） | 16 MiB SPI flash 直读窗口；SPI 控制器同基址 | U-Boot env 在 0xbf020000 被扫描（DJI setup）；ART 校准以 0xbfff1000 读取；`ath79_spi_probe` 资源 0x1f000000 [确认] |

SPI flash 分区（mtdparts，字节）：0x00000 u-boot(128K)、0x20000 u-boot-env(64K)、0x30000 kernel(1088K)、0x140000 rootfs(15040K)、0xff0000 art(64K)、0x30000 firmware(16128K，重叠视图)。ART 关键内容：+0 为 6 字节 MAC 样值 `60 60 1f 25 78 94`，+0x1000 起 4 KiB WMAC 校准（EEPROM 含占位 MAC `11:22:33:44:55:66`），+0x8000 起 AP 配置文本。env 含 `macaddr=34:d2:62:9e:df:f4`、`country_code=392`、`firmware_version=5.0.0.6`。

## 3. 机器/板级初始化链

### 3.1 命令行来源 [确认]

`setup_arch` 0x80334b38 → `prom_init` 0x80329670 →：
- 0x80329670 调 `ath79_use_image_cmdline` 0x80329434；
- 0x80329434 以固定地址 0x80060408 读 `CMDLINE:` 前缀，取 `__image_cmdline`（0x80060410）：若首字节为 `-` 则直接复制其后内容，否则先追加一个空格（`s_set_mode+0x10`，0x802d6fc8）再复制自 +8 起的 `board=...` 串。最终写入 `arcs_cmdline` 0x80356838。
- `prom_init` 还查 U-Boot env（`ath79_prom_find_env` 0x80329518）处理 `ethaddr=`、`board=` 的 RouterStation 特例；`myloader_get_info` 0x8033e00c 可覆盖 board（WP543/WPE72 魔数 0x640/0x672）。
- `setup_arch` 再向 `arcs_cmdline` 追加空格 + 默认串 0x80355838：
  `mtdparts=spi0.0:128k(u-boot),64k(u-boot-env),1088k(kernel),15040k(rootfs),64k(art),16128k@192k(firmware) root=/dev/mtdblock3 rootfstype=squashfs,jffs2 noinitrd`
  指令见 0x80334bf0/0x80334bf8 `lui s1/s0,0x8035`，0x80334bfc `lb v0,0x5838(s1)`，0x80334c1c `addiu a1,s1,0x5838`；随后 `strlcpy` 到 0x8034f714/0x80357838 并 `parse_early_param`（0x80334c54 `jal 0x8032751c`）。

### 3.2 早参表与 board= [确认]

内核早参表在文件 0x2fd5a0–0x2fd930（VA 0x8035d5a0–0x8035d930），76 项，每项 12 字节 `{name*, handler*, early}`。其中：
- 0x8035d66c：`board=` → `mips_machtype_setup` 0x80335b3c
- 0x8035d714：`machtype=` → 同一处理器
- 0x8035d660：`lpj=` → `lpj_setup` 0x80329408；0x8035d678 `kmac=` → 0x8032beac；0x8035d684 `ethaddr=` → 0x8032be84。

`mips_machtype_setup`（0x80335b3c）从 0x8035de44 起以 16 字节步进扫描机器表，逐字节比较 entry[1] 与 board 串（内联 strcmp）；命中即写 `DAT_8030d240 = entry[0]`（机器类型）并返回 0，否则返回 1。`mips_machine_setup`（0x80335c48）再按 `DAT_8030d240` 命中同一表，调用 `mips_set_machine_name(entry[2])`（0x803346e4，打印 `MIPS: machine is %s`，格式 0x802d37b4）后跳转 entry[3] 执行板级 setup。

### 3.3 机器表与 DJI 表项 [确认]

机器表基址 0x8035de40（首字 0x200 为表头/计数区），有效表项从 0x8035de44 开始，每项 16 字节：
`{u32 mach_type; char *uboot_board; char *display_name; void (*setup)()}`，结束于 0x8035e780，共 147 项。

- 通用项 0x8035de44：type=0，name “Generic”，display “Generic AR71XX/AR724X/AR913X based board”，setup=`ath79_generic_init` 0x803299e8。
- DJI 项 **0x8035e484**：type=**0x75**，name=**“DJI-RM-WIFI-v2”**（串 0x8035cc27），display=**“DJI RM-WIFI v2”**（0x8035cc36），setup=**`dji_rm_wifiv2_setup` 0x8033201c**。其前项 0x8035e474 为 TL-WR1041N-v2(0x74)，后项 0x8035e494 为 TL-WR1043ND(0x76)，说明 DJI 项插入了原连续序列。
- `mips_set_machine_name` 把 DJI 显示名写入 0x8031f504 缓冲区，最终成为 `/proc/cpuinfo` 的 `machine : DJI RM-WIFI v2`（设备 metadata 实测）。

### 3.4 `dji_rm_wifiv2_setup`（0x8033201c）逐步 [确认，除非注明]

反编译（`analysis/kernel/vmlinux_out/8033201c_FUN_8033201c.c`）：

1. `get_random_bytes(&local_18,1)` 两次（调用 0x801446dc，kallsyms 名 `get_random_bytes`），结果写入 MAC 缓冲 0x803252e0+4/+5（随机兜底）。
2. 从 **0xbf020000** 起逐字节扫描至 0xbf02ffff，匹配串 `macaddr`（0x802d27c0）并接受后继 `=`；把十六进制文本用 `sscanf` 格式 0x802d27d4（`%hhx:...`）写入 0x803252e0–0x803252e5，正常时覆盖全部 6 字节；env 缺失时保留随机尾部。
3. `ath79_register_usb()` 0x8032c5e0（按 strap 决定角色，见 §7）。
4. `ath79_register_m25p80(&DAT_80318970)` 0x8032c1cc：向 spi0.0（board_info 的 bus=0、chip_select=0，位于 0x80315724）注册 `m25p80`；`platform_data`=0x80318970，其类型串为 `cmdlinepart`（0x80318988）；控制器 pdata 置 num_chipselect=1。分区由 mtdparts 解析。
5. `printk("@@ del eth0")`（串 0x802d27c8）。
6. `ath79_register_wmac(0xbfff1000, /*mac*/0x803252e0)` 0x8032ce64：复制 0x1000 字节校准数据到 0x803159ac，复制 6 字节 MAC 到 0x803822b8，按 SOC 0xb 设 `ar934x_wmac`、寄存器 0x18100000–0x1811ffff，注册 `ath9k` 平台数据。
   - 0xbfff1000 − 0xbf000000 = 0xff1000 = ART 分区（0xff0000）+0x1000。
7. 返回前不调用 `ath79_register_eth`/`ath79_register_mdio`，也不注册 LED/按键（对照：TL-WR1041N-v2 的 setup 0x80331f38 才注册 GPIO 11/12/13 三灯、GPIO14 reset 键、MDIO 与 eth，见 §11.3）。[确认]

### 3.5 其他板级基址

`plat_mem_setup` 0x80329a28 设 `ath79_reset_base=0xb8060000`、`ath79_gpio_base` 初始化在 `ath79_gpio_init` 0x8032a938（0xb8040000）、DDR/PLL 基址；由复位寄存器 0x18060090 的 SOC ID 0x120 映射为片上类型 0xb（AR9342），打印 “Atheros AR… rev %u”。`ath79_clocks_init` 0x8032a14c 用 strap 0x180600b0 bit4 选 25/40 MHz 参考并计算 CPU/DDR/AHB/Ref。

## 4. 分区、root 选择与 mtdsplit [确认]

- `cmdlinepart` 解析由 `spi0.0` mtdparts 驱动；`mtd: cmdlinepart` 串 0x802d1730。
- `add_mtd_device` 0x800ae684：设备加入后若 `mtd->name == "rootfs"`（0x802d215c）且尚无 root 设备，打印 `mtd: device %d (%s) set to be root filesystem`（0x802e6e3c），并写 `_DAT_8036200c = dev | 0x1f00000`（root dev）。
- `mtd_partition_split` 0x801a74a8：对每个新分区，若名为 `rootfs` 则用 `mtd_get_squashfs_len` 0x801a6f14 校验 `hsqs` 魔数并在 squashfs 末尾派生 `rootfs_data`；若名为 `firmware` 则 `run_parsers_by_type(mtd,2)` 0x8020c424 调用 firmware 拆分器。
- 本机 rootfs 是 **JFFS2**，故日志出现 `mtdsplit: no squashfs found in "rootfs"` 与 `"spi0.0"`；内核默认串提供 `root=/dev/mtdblock3`（映射 31:3），U-Boot env 另带 `root=31:03`；最终挂载 `/dev/root` jffs2（日志 `VFS: Mounted root (jffs2 filesystem)`）。
- mtdsplit 消息与解析器符号：`mtdsplit_parse_squashfs` 0x801a9ff8 / `mtd_get_squashfs_len` 0x801a6f14；`mtdsplit_seama_init` 0x80340d20、`mtdsplit_squashfs_init` 0x80340d44、`mtdsplit_uimage_init` 0x80340d68、`mtdsplit_lzma_init` 0x80340d98。

## 5. RM 专有内核修改清单

| 编号 | 修改 | VA/文件偏移 | 证据 | 等级 |
|---|---|---|---|---|
| K-01 | 自定义 OpenWrt 镜像头 + NOP 雪橇 + 镜像内 CMDLINE 块 | mtd2 头；0x80060400–0x8006042f | 头字段/`j 0x80064a90`/ASCII | 确认 |
| K-02 | `__image_cmdline` 与 `ath79_use_image_cmdline` 命令行注入 | 0x80060410；0x80329434（文件 0x2c9434） | kallsyms；反汇编 0x80329730/58 调用；复制 `+8` 后的 board= | 确认 |
| K-03 | 早参表新增 `board=`/`machtype=` | 0x8035d66c/0x8035d714，handler 0x80335b3c | 表记录 + `mips_machtype_setup` 字符串比较 | 确认 |
| K-04 | 机器表插入 DJI 项 type 0x75 | 表 0x8035de40；DJI 0x8035e484 | 表结构/名串/`dji_rm_wifiv2_setup` | 确认 |
| K-05 | DJI setup：USB/SPI/WMAC，禁用 eth0 | 0x8033201c | 反编译 6 步 + `@@ del eth0` | 确认 |
| K-06 | WMAC 校准来自 ART+0x1000，MAC 由 env `macaddr` 覆盖、随机预置兜底 | 0xbfff1000、0xbf020000、0x803252e0 | setup 反编译、字符串 `macaddr`/格式串 | 确认 |
| K-07 | USB 角色由 strap bit7 决定，gadget 时注册 ci_hdrc_ar9xxx | `ar9xxx_ci_usb_setup` 0x8032c4c0；`ath79_register_usb` 0x8032c5e0 | 反编译的 `^0x80)>>7` 分支、`ci_hdrc_ar9xxx` 串 0x802d0fa4、资源 0x1b000000/IRQ3 | 确认 |
| K-08 | 强制 `mtdparts=spi0.0:...` 与 root=/dev/mtdblock3 | 串 0x80355838 | setup_arch 反汇编 0x80334bf0–0x80334c24 | 确认 |
| K-09 | 内建 rootfs 自动 root 与 rootfs_data/firmware 拆分 | 0x800ae684、0x801a74a8、0x8020c424 | 字符串 `rootfs`、函数反编译、日志 | 确认 |
| K-10 | 内建 ath79 硬件看门狗（默认 15 s） | 设备 0x18060008；probe 0x800c4134 | 资源构造、misc_register(`watchdog`)、默认值文件 0x2c4b6c=0xf | 确认 |
| K-11 | 新增导出符号 `ath79_reset_base` 供模块读 strap | 变量 0x8038224c；ksymtab 名 0x802fa3b9 | `__ksymtab` 项 `{value 0x8038224c,name}` @文件 0x296908（VA 0x802f6908） | 确认 |
| K-12 | 导出 `ath79_gpio_base`（模块/驱动使用） | 0x8038219c；ksymtab 名 0x802fa381 | ksymtab @0x296900 | 确认 |
| K-13 | DDR flush 钩子供 eth/WMAC DMA | `ath79_ddr_flush_ge0/1` 0x800c2d54/5c | kallsyms | 强推断 |
| K-14 | 复位/挂起入口指向 ath79_restart/halt | `_DAT_80382050/_80382054` 由 plat_mem_setup 写 0x800c3120/0x800c349c | 0x80329d00 附近赋值与 symbol | 确认 |

> 注：K-01/K-02/K-03/K-08/K-09 属 OpenWrt 通用机制在 DJI 上的定制用法，但 DJI 的表项与固定串是板级数据。

## 6. RM 私有模块（rootfs，非内核内建）

内核本身只提供 generic 设施（debugfs、GPIO、字符设备、SPI、RNG）。设备日志中的 RM 消息来自下列 rootfs 模块，路径与 ABI 如下：

### 6.1 `rm_debugfs.ko`（`/lib/modules/3.10.49/rm_debugfs.ko`）

- `init_module`（Ghidra 0x10000，文件 0x0）：打印 `rm_debugfs module init`；`debugfs_create_dir("rm_debugfs")`、子目录 `$LC2`（`reg`）、`debugfs_create_u32("host_mode",0400,...,&host_mode)`；
- host_mode 计算：`host_mode = ((*(u32 *)(ath79_reset_base + 0xb0) ^ 0x80) & 0xff) >> 7;`（依赖内核导出符号 `ath79_reset_base`，`__versions` 明确签名）。
- 路径实测：`/sys/kernel/debug/rm_debugfs/reg/host_mode`（rm_init.sh 第 32 行读取）。[确认]
- exit 仅打印 `rm_debugfs module exit`。

### 6.2 `rm_oled_driver.ko`

- 字符设备名 `rm_oled`，动态主设备号（`alloc_chrdev_region`），class/device 均 `rm_oled`；
- GPIO 表在 `.init.data` 文件 0x1060：`oled_clk`=1、`oled_sdi`=0、`oled_dc`=2、`oled_rst`=3、`oled_cs`=17，全部输出；
- write：1 字节 `'U'` = 初始化+清屏+刷新；否则最多 1024 字节帧缓存写入后 `OLED_RefreshGram`；read 返回 1024 字节 gram。`OLED_WriteByte` 为 GPIO 位操作 SPI。

### 6.3 `rm_atsha204a_driver.ko`

- 字符设备 `rm_atsha204a`；GPIO 表（文件 0x950）`atsha204a_clk`=0、`atsha204a_sda`=1；
- write 依次发原始字节（位操作）；read 先发 0xC9，再按时钟读长度字节和负载（长度上限为用户缓冲）。用于 ATSHA204A 认证芯片。

### 6.4 `rm_ir_driver.ko`

- 字符设备 `rm_gpio_ir`，主设备号 0x62(98)、次 0；GPIO 参数 `gpio_ir_in` 默认 4（模块参数，boot log `gpio_ir_in_pin:4`），输入；
- ioctl：`0x20005300` 启动接收、`0x20005301` 停止；hrtimer 每 140 µs / 8 ms 采样，NEC 解码，结果 8 字节记录（类型+码）进 kfifo，`read` 取出。

### 6.5 `g_serial.ko` 与 `ci_hdrc.ko`

见 §7。

### 6.6 `art.ko` + `nart.out`（rootfs `/art`）

- `/art` 是 rootfs（JFFS2）内目录，不是 ART mtd；脚本 `remmoveko.sh` 在 host 模式杀 wifiapp/主机进程、卸载 ath/mac80211/cfg80211 后 `insmod /art/art.ko; /art/nart.out -console`。
- `art.ko` 注册主设备 63 的 `dk` 与主设备 64 的 `dk_uart`；核心是 CFI/AMD 命令序列（flash+0xAAA/0xAAAA 写 0xAA/0x55/0x80/0x30/0x50），提供 ioctl 3/4/5/6/9/0xa/0xc/0xd/0xe/0xf/0x10/0x1f/0x20 与 mmap，供 `nart.out` 直接擦写/校验 flash（ART 校准与 RF 测试）。
- `/dev/caldata` 由 rcS `mknod ... b 31 4` 建立，指向 ART mtdblock。

## 7. USB 角色与 gadget [确认]

- 内核 `ath79_register_usb` 0x8032c5e0 在 AR9342 分支：`ath79_device_reset_set(8)`、`reset_clear(0x10/0x800/0x20)`，CPU rev>2 时挂 `ar934x_usb_reset_notifier`，然后 `ar9xxx_ci_usb_setup`。
- `ar9xxx_ci_usb_setup` 0x8032c4c0：
  `u = ((*(u32*)(reset_base+0xb0) ^ 0x80)&0xff)>>7;`
  - u==0：注册 `ci_hdrc_ar9xxx` platform device（资源 0x1b000000 大小 0x200、IRQ 3、pdata 含 `usb_phy_generic`）；
  - u==1：注册 `ehci_platform`（0x1b000000）。
- 设备当前 strap bit7=1 → host_mode=0 → gadget。启机后 `rm_init.sh` 读 debugfs 同值；0 分支加载 configfs/udc-core/libcomposite/u_serial/ci_hdrc/usb_f_acm/usb_f_obex/usb_f_serial，再 `insmod g_serial.ko vid=65520 pid=8`；1 分支加载 cdc-acm/usb-storage/asix 等。
- `ci_hdrc.ko` 补丁（ELF 符号 `ci_hdrc_probe`，Ghidra 地址 0x102f8 / 文件 0x2f8）：创建 `ci_otg` workqueue 后**无条件** `_dev_info(dev,"doesn't support host\n")`（串 Ghidra 0x13c2c / 文件 0x3c2c），只调用 `ci_hdrc_gadget_init`，不调用 host init；角色数组 host=0、gadget 非 0，最终选 gadget。
- `g_serial.ko`：
  - 产品串默认 `.rodata.str1.4` 0x4b8 `DJI/RoboMaster MC02 Moudle v1.1`（“Moudle” 拼写如此）；
  - 模块参数 `vid`/`pid` 为 uint；初始化时把二者字节交换后分别写入描述符字段 DAT_00010744/idVendor 与 DAT_00010746/idProduct；
  - 默认 idProduct 存储 0xa6a4（LE 读 0xa4a6）；注释掉的命令是 `vid=1155 pid=22336`（十进制），实际 `vid=65520(0xFFF0) pid=8`；
  - 三种配置串：`CDC ACM config`/`CDC OBEX config`/`Generic Serial config`；启用 ACM 配置（`use_acm`）。
- 需模拟的 UDC 寄存器：cap 读 0xbb000100、op 0xbb000140（日志），以及 ChipIdea 端点/中断寄存器。

## 8. 看门狗与重启 [确认]

- `ath79_register_wdt` 0x8032ae68：构造平台设备 `ath79_wdt`，资源 0x18060008–0x1806000f，带 UART 时钟；无 IRQ。
- 驱动 probe 0x800c4134：取资源、时钟、misc_register（设备名 `watchdog`，串 0x802c03fa）、初始化最大超时并夹取 `DAT_80324b6c`（默认 **15 s**，文件 0x2c4b6c）。
- 打开 0x800c405c：先按 3 s 启动 WDT 再设默认超时；ioctl 0x800c3e94 支持 `WDIOC_GETSUPPORT(0x80285700)`、`SETTIMEOUT(0xc0045706)`、`GETTIMEOUT(0x40045707)`、`GETBOOTSTATUS(0x40045702)`、`KEEPALIVE(0x40045705)`；write 0x800c4374 识别 magic `'V'` 关闭 nowayout。
- release 0x800c4294：非 magic 关闭时不停表并打印 `ath79_wdt: device closed unexpectedly, watchdog timer will not stop!`（串 0x802ea814）。
- 重启 `ath79_restart` 0x800c349c：`ath79_device_reset_set(0x1000000)`（bit24 全复位）后死循环；`machine_restart`/`machine_halt` 由 plat_mem_setup 指向它。
- 软锁死/挂死检测：无 `soft lockup`/`Hung task` 字符串 → CONFIG_SOFTLOCKUP/HUNG_TASK 关闭 [推断]。
- 应用层无 `/dev/watchdog` 使用；wifiapp 有 `atsha204a_watchdog` 与 `country_code_watchdog` 文件，属业务看门狗 [确认]。

## 9. 内核配置（实测与推断）

IKCONFIG 未编译：全镜像无 `IKCFG_ST`/`IKCFG_ED`/gzip 头/`/proc/config` 串 [确认]。

| 配置 | 值 | 证据 | 等级 |
|---|---|---|---|
| CONFIG_KALLSYMS | y | 完整 addresses/names/markers/token/index 表（文件 0x232400 起 names 0x23e110，12096 项） | 确认 |
| CONFIG_KALLSYMS_ALL | n | 符号类型仅 T/t/W/A，仅一个数据符 `A_etext` | 确认 |
| CONFIG_KALLSYMS_BASE_RELATIVE | n | addresses 为绝对 0x80… | 确认 |
| CONFIG_IKCONFIG(_PROC) | n | 无任何 marker | 确认 |
| CONFIG_DEBUG_FS | y | debugfs 全实现、rcS 挂载、rm_debugfs 使用 | 确认 |
| CONFIG_MTD_CMDLINE_PARTS / MTD_BLOCK / MTDSPLIT* | y | `cmdlinepart`、`mtdblock`、mtdsplit 符号与初始项 | 确认 |
| CONFIG_JFFS2_FS | y | 根文件系统 jffs2、`jffs2_*` 符号 | 确认 |
| CONFIG_SQUASHFS | y | `init_rootfs` 注册 `squashfs` 与 inode cache 0x8033d22c | 确认 |
| CONFIG_ATH79_WDT | y | 驱动/平台设备内建 | 确认 |
| CONFIG_GPIO_SYSFS | y | wifiapp 使用 `/sys/class/gpio/*` | 强推断 |
| CONFIG_LEDS_GPIO | y | `leds-gpio` 串与 `ath79_register_leds_gpio` 实现（但 DJI 板未用） | 确认（能力） |
| CONFIG_KEYBOARD_GPIO_POLLED | y | `gpio-keys-polled` 实现（DJI 板未用） | 确认（能力） |
| CONFIG_SOFTLOCKUP/HUNG_TASK | n | 无串 | 推断 |
| CONFIG_MIPS_MACHINE/board 表 | 定制 | mips_machtype/mips_machine_setup | 确认 |
| 编译器 | GCC 4.8.3 OpenWrt/Linaro 2014.04 | 版本串 0x802c7f84 | 确认 |

其他可见能力：proc/sysfs/devpts/tmpfs、RNG 池（`nonblocking` 0x802e60b0）、serial8250/AR934X UART、ath79 SPI、EHCI/OHCI、ath9k 平台数据、mdiobus、input、netfilter/IPv6、squashfs/seama/uimage/lzma 拆分器。

## 10. 应用/loader 依赖接口

| 接口 | 生产者 | 消费者/用途 | 证据 |
|---|---|---|---|
| `/sys/kernel/debug/rm_debugfs/reg/host_mode` | rm_debugfs.ko | rm_init.sh 角色分支 | module 反编译 + 脚本第 32 行 |
| `/dev/rm_oled`（动态 major） | rm_oled.ko | wifiapp OLED 显示/LOGO/复位 | wifiapp 串、write/read 反编译 |
| `/dev/rm_atsha204a` | rm_atsha204a.ko | wifiapp 认证芯片读写 | 同上 |
| `/dev/rm_gpio_ir`（major 98） | rm_ir.ko | wifiapp 红外遥控（START/STOP ioctl、read 记录） | ioctl 常量 |
| `/dev/ttyATH0`、`/dev/ttyGS0` | serial8250、g_serial | 控制台/升级帧通道 | 两程序串 |
| `/dev/mtd0..5`、`/dev/mtdblock0..5`、`/dev/caldata(31:4)` | mtd/mtdblock、rcS | 升级、校准、nart | rcS、hotplug 10-ath9k-eeprom |
| `/dev/watchdog` | ath79_wdt misc | 可选守护 | 驱动 |
| `/dev/urandom`、`/dev/null`、`/dev/mem` | 内核 | 随机/杂项/调试 | 程序串与 dev 节点 |
| `/sys/class/gpio/{export,direction,edge,value,unexport}` | gpiolib | wifiapp 控制 IR/GPIO | wifiapp 串 |
| `/sys/class/leds/*` | leds-gpio（能力） | diag/led 脚本；注意 DJI setup 未注册，rootfs 期望 `dji*` 名与内核 `tp-link*` 名不匹配 | 01_leds/diag.sh 与 DJI setup 对照（推断会缺失） |
| `/sys/devices/platform/ci_hdrc/pools` | ci_hdrc debugfs | wifiapp 读 TD 池 | wifiapp 串 |
| `/proc/cpuinfo`、`/proc/stat`、`/proc/mtd`、`/proc/sys/*` | 内核 | 板名识别（`machine : DJI RM-WIFI v2`）、状态、sysctl | ar71xx.sh、wifiapp/rm_deamon 串 |
| `/proc/sys/kernel/{hostname,core_pattern,hotplug}` | 内核 | rcS/wifiapp 设置 | rcS、wifiapp |
| configfs、libcomposite、udc-core | 模块 | g_serial 复合设备基础 | rm_init.sh |
| `/dev/dk`(63)、`/dev/dk_uart`(64) | art.ko | nart 擦写/校验 flash、mmap | art.ko 反编译/串 |
| `/art/remmoveko.sh`、`/art/art.ko`、`/art/nart.out` | rootfs JFFS2 | host 模式 RF 测试 | 脚本 |

`rm_deamon`/`wifiapp` 自有文件：`/etc/robomaster/config/{appmd5,loader_param,country_code,firmware_version}`、`/tmp/rm_deamon.{client,server}`、`/tmp/rm_domain_socket`；升级/启动协议见 `analysis/UPGRADE_CHAIN.md`。

## 11. 模拟器需求（faithful board emulator）

### 11.1 CPU/SoC

- MIPS 74Kc（MIPS32r2，ASE mips16/dsp/dsp2，32 TLB，4 硬件断点），CP0 Status/Count/Compare 可用；BE、o32。
- AR9342 rev3；SOC ID 0x18060090 必须读出 0x120（映射为片上类型 0xb）。CPU 时钟由 strap 0x180600b0 bit4 选 25/40 MHz 基准后按 PLL 寄存器计算，日志 BogoMIPS 274.02。
- 复位寄存器模型：bit24 触发整机复位；USB 复位位集合 8/0x10/0x800/0x20；strap 0xb0 bit7=1（设备模式）。

### 11.2 内存与 flash

- DDR：物理 0 起，容量探测必须在 0x200000–0x8000000 间自洽（建议 64 MiB）；内核载入 0x60000，入口 0x80060000；保留 0x60000–0x360000。
- SPI flash 16 MiB 物理 0x1f000000，KSEG1 0xbf000000；实现直读窗口 + ath79 SPI 控制器（命令/片选）与 m25p80。
- 镜像内容：OpenWrt 头、CMDLINE 块、u-boot env（含 macaddr/country_code）、JFFS2 rootfs（含 /art）、ART（MAC 样值、+0x1000 校准 EEPROM、+0x8000 配置）。
- ART+0x1000 必须含有效但带占位 MAC 的 ath9k EEPROM（11:22:33:44:55:66），使驱动走 random MAC 路径（与日志一致）。

### 11.3 外设

- UART 0x18020000（8250 兼容，ttyS0 控制台，115200）。
- GPIO 0x18040000：至少 18 线；必须支持方向/读/写与 GPIO sysfs。引脚占用：OLED clk1/sdi0/dc2/rst3/cs17、ATSHA clk0/sda1、IR 4。DJI 内核不注册 LED/按键；rootfs 的 LED 脚本很可能空跑，若追求完全一致可在模拟器外加同名 LED 让 diag 不报错。
- WMAC 0x18100000–0x1811ffff，IRQ 47；ath9k 平台数据含 cal 指针 0xbfff1000 与 MAC 指针；DDR flush 回调。
- ChipIdea UDC 0x1b000000–0x1b0001ff，IRQ 3；cap 寄存器 0xbb000100、op 0xbb000140；usb_phy_generic 子设备；仅 gadget 角色。需支持枚举、CDC ACM 配置 2、产品串。
- ath79 WDT 0x18060008（1 s 粒度 16 位）；misc `watchdog`、默认 15 s、magic close。
- SPI 控制器 0x1f000000（8 位 FIFO/片选）；DDR 控制器 0x18000000；PLL 0x18050000；ETH_CFG 0x18070000；ag71xx/MDIO 可选（DJI 不注册）。
- 中断控制器按 AR934x 映射（UART/GPIO/USB 3/WMAC 47/WDT 无）。

### 11.4 固件/内核行为

- 必须实现 OpenWrt 头校验/LZMA 解压/entry 跳转；NOP 雪橇后 0x80060400 的 `j` 与 0x80060410 `__image_cmdline` 内容原样。
- 早参表 `board=` → 机器表项 0x75；`/proc/cpuinfo` 输出 `machine : DJI RM-WIFI v2`、`system type : Atheros AR9342 rev 3`。
- 强制命令行含 `mtdparts=spi0.0:...`、`root=/dev/mtdblock3`；cmdlinepart 生成 6 个分区并派生 firmware 重叠视图；rootfs 为 JFFS2 时 rootfs_data 拆分失败但 root 仍自动设定。
- USB 角色分支与 `host_mode` debugfs 必须一致；设备模式加载 g_serial（VID 0xFFF0/PID 0x0008、产品串 `DJI/RoboMaster MC02 Moudle v1.1`）。
- 宿主机模式（bit7=0）要能挂载 asix 网卡、走 wlan0 站点模式并执行 remmoveko/nart；ART 擦写语义（CFI AMD）需可写。

## 12. 推断与未决

- RAM 具体容量（32 或 64 MiB）未从日志确认；探测函数上限 128 MiB。
- 0x8035de40 表首 0x200 的含义（表头/最大类型）未定。
- UART IRQ 号、GPIO IRQ 号未从资源结构直接提取（serial8250 pdata 中含 0x2/0x3 字节，可能为 IRQ 2/3 组合）。
- DJI 板不注册 LED/按键，但 rootfs 仍配置 `dji*` LED 与 reset 按钮脚本；两者是否在实机生效需上机验证（很可能 LED 缺失、按键仅 U-Boot recovery 有效）。
- `ath79_register_m25p80` 平台数据字段布局按 `flash_platform_data` 推断；`cmdlinepart` 串位于 +0x18。
- 软锁死/Hung task 关闭为字符串推断，未做行为测试。
- `djiled` 在内核与 rootfs 均无字符串；灯光由 OLED（wifiapp）与 `/sys/class/leds` 脚本承担（后者在 DJI 板上很可能无节点）。`appmd5`/`loader_param` 是纯用户态文件（`/etc/robomaster/config/`），内核无解析器；`/art` 只是 rootfs 目录名，内核只在 WMAC 校准与 ART mtdblock 上接触 ART 内容。[确认/推断]

## 附录 A：地址→证据索引

| VA（基址 0x80060000） | 文件偏移 | 内容 |
|---|---|---|
| 0x80060000 | 0x0 | 入口 NOP 雪橇 |
| 0x80060400 | 0x400 | `j 0x80064a90` / `nop` |
| 0x80060408 | 0x408 | `CMDLINE:board=DJI-RM-WIFI-v2 console=ttyS0,115200` |
| 0x80060410 | 0x410 | `__image_cmdline`（kallsyms） |
| 0x80064a90 | 0x4a90 | kernel_entry（清 BSS/设 gp/sp） |
| 0x801446dc | 0xe46dc | `get_random_bytes` |
| 0x801a6f14 | 0x146f14 | `mtd_get_squashfs_len` |
| 0x801a74a8 | 0x1474a8 | `mtd_partition_split` |
| 0x800ae684 | 0x4e684 | `add_mtd_device`（rootfs 自动 root） |
| 0x800c3120/0x800c349c | 0x63120/0x6349c | `ath79_halt` / `ath79_restart` |
| 0x800c3e94 / 0x800c405c / 0x800c4134 / 0x800c4294 / 0x800c4374 | 0x63e94/0x6405c/0x64134/0x64294/0x64374 | WDT ioctl/open/probe/release/write |
| 0x8020c424 | 0x1ac424 | `run_parsers_by_type` |
| 0x802d0d44 | 0x270d44 | `serial8250` |
| 0x802d0fa4 | 0x270fa4 | `ci_hdrc_ar9xxx` |
| 0x802d1730 | 0x271730 | `cmdlinepart` |
| 0x802d215c | 0x27215c | `rootfs` |
| 0x802d27c0/cc/d4 | 0x2727c0… | `macaddr` / `@@ del eth0` / `%hhx…` |
| 0x802d37b4 | 0x2737b4 | `MIPS: machine is %s` |
| 0x802e6e3c | 0x286e3c | root 设备设置消息 |
| 0x802e7428/0x802e73f4 | 0x287428/0x2873f4 | mtdsplit 无 squashfs/读错误消息 |
| 0x802ea814 | 0x28a814 | WDT 异常关闭消息 |
| 0x802c03fa | 0x2603fa | misc 名 `watchdog` |
| 0x802d0194 | 0x270194 | `Kernel command line: %s` |
| 0x80318970 | 0x2b8970 | SPI flash 平台数据（+0x18 `cmdlinepart`） |
| 0x8031f504 | 0x2bf504 | machine_name 缓冲（`Unknown` 初值） |
| 0x803252e0 | 0x2c52e0 | DJI MAC 缓冲 |
| 0x8033201c | 0x2d201c | `dji_rm_wifiv2_setup` |
| 0x80335b3c / 0x80335c48 / 0x803346e4 | 0x2d5b3c/5c48/46e4 | machtype/machine setup/machine name |
| 0x80334b38 / 0x80334ad0 | 0x2d4b38/4ad0 | setup_arch / arch_mem_addpart |
| 0x803543f4 | 0x2f43f4 | TL-WR1041N-v2 LED 表（3×16 B） |
| 0x803543cc | 0x2f43cc | TL-WR1041N-v2 按键表（1×0x28 B，code 408/gpio14/active_low/“reset”） |
| 0x80355838 | 0x2f5838 | 强制 mtdparts+root 默认串 |
| 0x80356838 | 0x2f6838 | arcs_cmdline |
| 0x8035d5a0–0x8035d930 | 0x2fd5a0… | 76 项早参表；`board=`@0x8035d66c |
| 0x8035de40–0x8035e780 | 0x2fde40… | 147 项机器表；DJI@0x8035e484(type 0x75) |
| 0x8035cc27/0x8035cc36 | 0x2fcc27/36 | “DJI-RM-WIFI-v2” / “DJI RM-WIFI v2” |
| 0x8038224c / 0x8038219c / 0x80382178 / 0x80382244 | 0x32224c/0x32219c/0x322178/0x322244 | reset/gpio/ddr/pll 基址变量 |
| 0x8038d0f4 | 0x32d0f4 | WDT 寄存器基址变量（运行期 0x18060008） |
| 0x802fa3b9（ksymtab 名） | 0x29a3b9 | `ath79_reset_base` 导出名；值项 @VA 0x802f6908（文件 0x296908） |
| 0x802fa381 | 0x29a381 | `ath79_gpio_base` 导出名；值项 @文件 0x296900 |

## 附录 B：kallsyms 关键名（供交叉引用）

`start_kernel` 0x80327584；`setup_arch` 0x80334b38；`prom_init` 0x80329670；`ath79_use_image_cmdline` 0x80329434；`ath79_prom_append_cmdline` 0x803294cc；`ath79_prom_find_env` 0x80329518；`ath79_generic_init` 0x803299e8；`ath79_setup` 0x803299f0；`mips_machtype_setup` 0x80335b3c；`mips_machine_setup` 0x80335c48；`mips_set_machine_name` 0x803346e4；`dji_rm_wifiv2_setup` 0x8033201c；`ath79_register_usb` 0x8032c5e0；`ar9xxx_ci_usb_setup.constprop.4` 0x8032c4c0；`ath79_register_m25p80` 0x8032c1cc；`ath79_register_wmac` 0x8032ce64；`ath79_register_wdt` 0x8032ae68；`ath79_wdt_probe/release/ioctl/write` 0x800c4134/4294/3e94/4374；`ath79_restart` 0x800c349c；`plat_mem_setup` 0x80329a28；`add_mtd_device` 0x800ae684；`mtd_partition_split` 0x801a74a8；`run_parsers_by_type` 0x8020c424；`get_random_bytes` 0x801446dc。

（完）
