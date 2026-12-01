# MC02 私有内核模块 ABI 报告（QEMU 设备桩规格）

日期：2026-12-01。对象：RoboMaster MC02（DJI-RM-WIFI-v2，AR9344/AR71xx，Linux 3.10.49，MIPS32r2 BE）。
本报告是 `analysis/qemu` 设备桩/用户态替代层（LD_PRELOAD）的接口契约。凡结论均附地址或指令证据；“推断”单独标注。

分析材料与方法：

- 模块：`rootfs_dump/20261130-175320/lib/modules/3.10.49/{rm_debugfs,rm_oled_driver,rm_atsha204a_driver,rm_ir_driver,g_serial}.ko`（REL、未剥离、含符号）。
- ART 被接收器漏掉的 `/art` 已用 jefferson 从 JFFS2 恢复：`analysis/rootfs_jffs2/art/{art.ko,nart.out,remmoveko.sh}`；`art.ko` 一并纳入本报告。
- Ghidra 12.2 + JDK 25（`analysis/ghidra_env.sh`，工程 `RM_Modules`）。REL 模块由 Ghidra 应用重定位后反编译；`nart.out` 无节头，以 `BinaryLoader` 基址 `0x400000` 导入。交叉核对 `readelf -sW/-rW/-SW/-x`、`strings -t x`、原始指令 dump（`xxd` + 手工 MIPS 解码）。
- 应用侧证据来自 `rootfs_dump/20261130-175320/usr/bin/wifiapp` 的既有反编译 `src/decomp/cluster_12_atcab.c`、`cluster_13_atcah_atsha.c`、`cluster_24_misc_4.c`、`cluster_06_ui_render.c`、`cluster_11_armor_ir.c`，以及 `usr/bin/rm_deamon` 的字符串。
- 所有“地址”均为 Ghidra 装载地址（.ko：file offset + 0xFFC0；.text 基址 0x10000）；反编译副本在 `analysis/kernel/excerpts/`，Ghidra 全量导出在 `analysis/kernel/ghidra_out/`。

证据等级标记：**[确认]** 指令/符号/重定位直接可见；**[推断]** 由结构或行为推得，未逐条指令证实。

---

## 0. 总表

| 模块 | 设备/接口 | 主:次 | 类/媒体 | 关键 ioctl | fops 证据 |
|---|---|---|---|---|---|
| rm_debugfs | debugfs `rm_debugfs/reg/host_mode`（u32, 0400） | — | debugfs | — | 无 cdev，仅 debugfs |
| rm_oled_driver | `/dev/rm_oled` | 260:1 | char，class `rm_oled` | 0x20006b00..0x20006b03 | .data+0x0 @0x10fa0 |
| rm_atsha204a_driver | `/dev/rm_atsha204a` | 261:1 | char，class `rm_atsha204a` | 0x80046b01 | .data+0x0 @0x10890 |
| rm_ir_driver | `/dev/rm_gpio_ir` | 98:0 | char，class `rm_gpio_ir` | 0x20005300/0x20005301 | .rodata+0x20 @0x10990 |
| g_serial | `/dev/ttyGS0`（ACM gadget） | — | USB composite | — | composite driver @0x10790 |
| art.ko | `/dev/dk0` | 63:0 | char，class `dk` | 3,4,5,6,9,0xA,0xC,0xD,0xE,0xF,0x10,0x1F,0x20 | .data+0x0 @0x13480 |

`/dev` 实体节点（rootfs_dump 中可见，确认编码）：`rm_oled` crw 260,1；`rm_atsha204a` crw 261,1；`rm_gpio_ir` crw 98,0；`caldata` brw 31,4（=mtdblock4）；`mtd4` crw 90,8。

模块加载顺序（`etc/robomaster/bin/rm_init.sh`）：先 `insmod rm_debugfs.ko`，读 `host_mode`；为 0 时加载 gadget 栈与 `rm_oled/rm_atsha204a/rm_ir`，再起 `rm_deamon`；非 0 时加载 USB 主机栈并执行 `sh /art/remmoveko.sh`（`rm_init.sh:23,32,43-44,86-89`）。`rm_debugfs.ko` 最先加载，其余 RM 驱动只在 host_mode=0 时加载 [确认，脚本]。

所有模块 `.modinfo` 无 `vermagic=`（仅 license/depends/parmtype），见各 `excerpts/*/strings.txt`；推断为出厂时统一裁剪，QEMU 用 `insmod` 不受版本魔数约束 [推断]。`/etc/modules.d/52-usb-serial-gadget` 与 `81-rm_ir_driver` 也登记了 `g_serial`、`rm_ir_driver`（热插拔/启动时的补充加载路径）。

---

## 1. rm_debugfs.ko

### 1.1 注册

整个模块只有 `init_module`（0x10000）与 `cleanup_module`（0x100a0），无 cdev、无 class、无 module_param。`init_module` 指令序列 [确认]：

```
0x10010 jal printk                     ; "rm_debugfs module init\n"（.rodata 0x00）
0x10020 jal debugfs_create_dir         ; a0="rm_debugfs"（.rodata 0x18），a1=0
0x10038 jal debugfs_create_dir         ; a0="reg"（.rodata 0x24），a1=root
```

重定位 `.rel.text`：`$LC1`（addend 0x18）在 0x18/0x1c，`$LC2`（addend 0x24）在 0x28/0x30，`rm_debugfs_root` 在 0x2c/0x3c，`reg_dir` 在 0x40/0x44，见 `excerpts/rm_debugfs/relocs.txt`。

### 1.2 host_mode 计算与文件

```
0x10048/0x1004c  lui/lw ath79_reset_base       ; 取全局 __iomem 指针
0x10058          lw  v1,0xb0(v1)               ; 读复位寄存器 u32
0x10064          xori v1,0x80
0x10068          ext  v1,v1,0x7,0x1            ; 取 bit7
0x10078          sw   v1,host_mode(.bss+0)
0x10074          jal debugfs_create_u32         ; "host_mode"(0x28), mode=0x100(0400), parent=reg_dir, &host_mode
0x10084          jal printk                      ; "host_mode:%d\n"(0x34)
```

即 `host_mode = ((*(u32*)(ath79_reset_base+0xb0) ^ 0x80) >> 7) & 1`：复位寄存器 bit7 为 0 → `host_mode=1`，为 1 → `host_mode=0` [确认指令；strap 语义推断]。文件为 debugfs u32，mode `0400`（root 只读；root 受 CAP_DAC_OVERRIDE 可写，但驱动只在 init 采样一次，写入不改寄存器也不重载模块）。

`cleanup_module` 只 `printk("rm_debugfs module exit\n")`（0x100a0），不删除 debugfs 节点 [确认]。

### 1.3 应用侧

只有 `/etc/robomaster/bin/rm_init.sh:32` 读取：`HOST_MODE=$(cat /sys/kernel/debug/rm_debugfs/reg/host_mode)`，随后 `[[ "$HOST_MODE" = "0" ]]` 分流。wifiapp/rm_deamon 不读该文件（字符串检索无 `/sys/kernel/debug`）。

### 1.4 桩契约

QEMU 内核需在 debugfs 中创建 `/sys/kernel/debug/rm_debugfs/reg/host_mode`，属主 root，模式 0400，内容 `0\n` 或 `1\n`（u32 文本）。推荐值 `0`（设备模式，进入 wifiapp/OLED/ATSHA/IR 链路）。如需主机模式置 `1`。无 ioctl。

---

## 2. rm_oled_driver.ko

### 2.1 注册

`init_module` @0x108a0 [确认]：

```
0x108c8  jal printk                       ; "hello,rm_oled"
0x108d0  lw v0,0x1010(s1)                 ; .data+0x70 = 0x104（主设备号 260）
0x108d4  lw v1,0x100c(s3)                 ; .data+0x6c = 1（次设备号）
0x108e4  sw a0,0x11b0                     ; devnum = major<<20|minor
0x108f0/0x108f4  jal register_chrdev_region(devnum,1,"rm_oled")   ; major!=0 分支
0x10904/0x10910  jal alloc_chrdev_region(&devnum,0,1,"rm_oled")   ; major==0 分支（本镜像不走）
0x10954  jal cdev_init(&cdev,&fops@0x10fa0)
0x10964  jal cdev_add(&cdev,devnum,1)
0x10980  jal __class_create(&__this_module,"rm_oled",0x10000)
0x109d0  jal device_create(class,NULL,devnum,NULL,"rm_oled")
0x109e8/0x109ec  li a0,1; jal FUN_000100ac ; ioremap/复位 GPIO 功能寄存器 0x1804006c
```

`.data` 原文：`0x6c=1`、`0x70=0x104`（`readelf -x .data`，见附录）。设备名与类名同为 `rm_oled`（.rodata 0xad0）。`FUN_000100ac(1)` 通过 `__request_region(0x1804006c,8)` + `__ioremap` 写 `0xb804006c`=0x42（或 0x40）配置 GPIO 复用。

GPIO 表在 `.init.data`（file 0x1060，5 项×12B，名/gpio/0）[确认]：`oled_clk`→1、`oled_sdi`→0、`oled_dc`→2、`oled_rst`→3、`oled_cs`→17。init 循环对每项 `gpio_request`、`gpio_direction_output(0)`、`gpio_set_value(1)`（0x109f4-0x10a20）。exit（0x107e8）逐个 `gpio_free` 并反注册。

### 2.2 file_operations

`.data` 0x0 @0x10fa0，重定位见 `excerpts/rm_oled_driver/relocs.txt`：

| 偏移 | 成员 | 值 | 证据 |
|---|---|---|---|
| 0x00 | owner | `__this_module` | .rel.data 0x0 |
| 0x04 | llseek | 0 | — |
| 0x08 | read | `rm_oled_dev_read`（0x10010） | .rel.data 0x8 |
| 0x0c | write | `rm_oled_dev_write`（0x104d4） | .rel.data 0xc |
| 0x20 | unlocked_ioctl | `FUN_00010658`（0x10658） | .rel.data 0x20 |
| 0x2c | open | .text+0（0x10000，ret 0） | .rel.data 0x2c |
| 0x34 | release | .text+8（0x10008，ret 0） | .rel.data 0x34 |

### 2.3 read / write 语义（含指令）

read @0x10010：

```
memset(fb,0,0x400)；n=min(count,0x400)
if (((n|buf|buf+n)&3)==0) __copy_user(buf, fb, n)   ; 0x10078 jalr __copy_user(0x12034)
if (a2==0) return n; else return -1                 ; 0x10090 li v0,-1; 0x100a0 movz v0,v1,a2
```

`a2` 是 `__copy_user` 的残差（成功为 0）。注意 memset 在拷贝**之前**，所以 read 总是返回**清零后的帧**（全 0），长度 `min(count,1024)`（count=0 时 0），失败 -1。

write @0x104d4：

```
memset(fb,0,0x400)；若 count<0x401 且 count==1 且 buf[0]=='U'(0x55):
    FUN_000102f4(); OLED_Clear(1); OLED_RefreshGram(); printk("write count is %d,*buf is 0x%x+++++++++++++\n"); return 1
若 count>=0x401 则 count=0x400
__copy_user(fb, buf, count); 成功(a2==0) → OLED_RefreshGram(); return count; 失败 → -1
```

`U` 单字节是“重初始化并显示全亮”快捷命令；常规 1024 字节写会整帧刷新。返回值为写入长度（1024）或 -1。

### 2.4 ioctl（`_IOC` dir=0/type=0x6b/size=0x2000/nr）

`FUN_00010658` @0x10658 [确认，0x10658-0x107b8]：

| 命令 | nr | 行为 | 返回 |
|---|---|---|---|
| 0x20006b00 | 0 | `FUN_000102f4()` 面板初始化 + `OLED_Clear(1)` 全亮 + 刷新 | 0 |
| 0x20006b01 | 1 | 把 `.rodata` `LOGO_BMP`(0xbe0, 1024B) 逐点画入帧缓冲后刷新 | 0 |
| 0x20006b02 | 2 | `gpio_set_value(17,0)`（CS/使能有效） | 0 |
| 0x20006b03 | 3 | `gpio_set_value(17,1)`（关） | 0 |
| 其它 | — | `printk("###Unknown command: magic 0x%02X, number %d###", cmd>>8, cmd&0xff)` | -EINVAL（0xffffffea） |

参数 `arg` 未使用。

### 2.5 帧缓冲与面板时序（渲染所需全部信息）

帧缓冲 `.bss` 1024 字节；布局为 **列-页交错**：字节 `fb[x*8 + page]` 的 bit `(y&7)` 对应像素 `(x, page*8+y)`（`OLED_DrawPoint` 0x105d4：`off = x*8 + (int8)y>>3`，bit `1<<(y&7)`；param3=1 置位、2 取反、其它清位）。

`OLED_WriteByte(data,dc)` @0x10148：`gpio_set_value(2, dc!=0)`；8 次：`gpio_set_value(1,0)`（CLK 低）、`gpio_set_value(0, data&0x80 ? 1:0)`（SDI，MSB 先行）、`data<<=1`、`gpio_set_value(1,1)`（CLK 高）。CS(17) 保持静态。

`OLED_RefreshGram` @0x101d4：对 page=0xB0..0xB7：发命令 `page`、`0x10`、`0x02`，随后发 128 个数据字节 `fb[x*8+page]`（x=0..127）。

初始化序列 @0x102f4（DC=0 命令）：`AE 00 10 40 81 CF A1 C8 A6 A8 3F D3 00 D5 80 D9 F1 DA 12 DB 40 20 02 8D 14 A4 A6 AF AF`，然后 `OLED_Clear(0)`、`B0 10 02`；RST(3) 先低后高，前置约 600 ms 逐毫秒延时。

`LOGO_BMP`（`.rodata` 0xbe0，符号 LOGO_BMP，1024B，列主序）：ioctl 0x6b01 对每个 x=0..127、page=0..7 取 `logo[x*8+page]`，对 bit7..0 逐位以 `OLED_DrawPoint(x, page*8+bit, MSB)` 画点。

`OLED_Clear(mode)` @0x10280：mode=1 全 0xFF、0 全 0x00、2 按字节取反（按列字节序）。

### 2.6 桩契约

创建字符设备 `/dev/rm_oled` 260:1。read：返回全 0 的 1024B 帧（长度=min(count,1024)，与驱动一致）。write：1024 字节覆盖帧缓冲并“刷新”；单字节 `'U'` 触发初始化+全亮；返回入参长度/1。显示端应按 write 的刷新事件渲染，而不是 read。ioctl 按表实现（6b00 重置+全亮、6b01 画 LOGO、6b02/6b03 记录使能）。建议把每次刷新按 SSD1306 帧转 PPM（128×64，采样 `fb[x*8+p]>>(y&7)`）。

---

## 3. rm_atsha204a_driver.ko

### 3.1 注册

`init_module` @0x105e0 [确认]：major/minor 来自 `.data+0x70/.data+0x6c` = **261/1**；`register_chrdev_region(devnum,1,"rm_atsha204a")`（0x10634 分支）或 `alloc_chrdev_region(&devnum,0,1,...)`（0x10650）；`cdev_init(&cdev,&fops@0x10890)`（0x10694）；`cdev_add`（0x106a4）；`__class_create(...,"rm_atsha204a",0x10000)`（0x106c0）；`device_create(...,devnum,...,"rm_atsha204a")`（0x10710）；`FUN_0001049c(1)` 复用 GPIO 功能寄存器。

GPIO 表 `.init.data`（file 0x950）：`atsha204a_clk`→0、`atsha204a_sda`→1；init 循环 `gpio_request/direction_output(0)/set(1)`，exit(0x10538) `gpio_free(0/1)`。

### 3.2 file_operations

`.data` 0x0 @0x10890（同 OLED 布局）：

| 偏移 | 成员 | 值 |
|---|---|---|
| 0x08 | read | `rm_atsha204a_dev_read`（0x10364） |
| 0x0c | write | `rm_atsha204a_dev_write`（0x10214） |
| 0x20 | unlocked_ioctl | `FUN_00010444`（0x10444） |
| 0x2c/0x34 | open/release | .text+0 / .text+8（ret 0） |

### 3.3 ioctl

仅 `0x80046b01`（`_IOC` dir=2/type=0x6b/nr=1/size=4）[确认，0x10444]：

```
SDA(1)=0; __udelay(0x50)=80us; SDA(1)=1; return 0
其它：printk("bad arg,in the default!!\n"); return -EINVAL
```

即 CryptoAuth “wake token”（SDA 低脉冲）；调用方随后 `read(fd,buf,4)`，期望 `04 11 33 43`。

### 3.4 位操作（I2C 类，GPIO 0=SCL 1=SDA）

- START `FUN_00010010`@0x10010：SDA=1,1us; SCL=1,5us; SDA=0,4us; SCL=0,2us。
- 发送字节 `FUN_0001011c`@0x1011c：MSB 逐位置 SDA、SCL 高/低，第 9 拍释放 SDA 读 ACK；ACK(低)→`DAT_00010ab4=0`，NACK→该字节=1 并 STOP。
- ACK/NACK 拍 `FUN_00010070`@0x10070：SDA=arg，3us，SCL 高 4us，低 2us。
- STOP `FUN_000100d0`@0x100d0：SDA=0,1us; SCL=1,4us; SDA=1,4us。
- 读位 `FUN_000102b0`@0x102b0：释放 SDA，SCL 低 5us/高 2us，读 SDA 到 bit7。

### 3.5 write / read（线上协议）

write @0x10214（`len = count & 0xff`）：START → 发地址 `0xC8`（ACK 检查）→ 逐字节发用户缓冲并逐字节 ACK 检查 → STOP。返回：0 成功；地址 NACK `-1`；中途 NACK `-2`（0xfffffffe）。

read @0x10364（`len = count & 0xff`）：START → 发地址 `0xC9` → 读 1 字节 count 并存 `buf[0]`、回 ACK；校验 `count>=4 && count<=len`，失败 STOP 并返回 `-3`（0xfffffffd）；否则循环读 `count-1` 字节（前 `count-2` 个回 ACK，最后一个回 NACK）→ STOP；成功返回 `len`。

线上字节序列 = `[0x03]`（word address=Command）+ CryptoAuth 包
`count | opcode | param/data(count-4 B) | CRC16[lo,hi]`，CRC-16 多项式 `0x8005`、MSB 先行、覆盖 `count` 字节起至最后一个数据字节（wifiapp `atCRC` 0x436e0c、`atCalcCrc` 0x436e68）。`[0x02]` 单字节为 Idle，`[0x01]` 为 Sleep（`atidle/atsleep`，0x439120/0x439158）。

### 3.6 wifiapp 实际命令集（ATCAH 库 + HAL 移植）

命令构造器在 `cluster_24_misc_4.c`，调用序列在 `cluster_12_atcab.c`。全部命令（opcode / count / 期望 read 长度 rsp_size）：

| 命令 | opcode | count | rsp_size | 说明 |
|---|---|---|---|---|
| Pause | 0x01 | 7 | 4 | |
| Read | 0x02 | 7 | 7 或 0x23（mode&0x80 时 32B） | 地址编码见下 |
| MAC | 0x08 | 7(无挑战)/0x27 | 0x23 | |
| HMAC | 0x11 | 7 | 0x23 | |
| Write | 0x12 | 0xB（4B 写）/0x27（32B 写，mode&0x80）；带 MAC 再 +0x20（→0x47） | 4 | |
| GenDig | 0x15 | 7/0xB/0x27 | 4 | |
| Nonce | 0x16 | 0x1B(mode<2)/0x27(mode3) | 0x23 / 4 | |
| Lock | 0x17 | 7 | 4 | |
| Random | 0x1B | 7 | 0x23 | |
| DeriveKey | 0x1C | 7/0x27 | 4 | |
| UpdateExtra | 0x20 | 7 | 4 | |
| Counter | 0x24 | 7 | 7 | |
| CheckMac | 0x28 | 0x54 | 4 | |
| Info | 0x30 | 7 | 7 | |
| GenKey | 0x40 | 7(公钥)/10(私钥) | 0x4B / 4 | |
| Sign | 0x41 | 7(+0x20 快照) | 0x43 | |
| ECDH | 0x43 | 0x47 | 0x23 | |
| Verify | 0x45 | mode0:0x47 / mode1,2:0x87 / mode3,7:0x5A | 4 | |
| PrivWrite | 0x46 | 0x4B | 4 | |
| SHA | 0x47 | 7+data_len | 4 或 0x23 | |

读地址编码（`atcab_get_addr` 0x434cb4）：zone0/1 `= (off&7)|((block&0xFF)<<3)`；zone2 `= (off&7)|(slot<<3)|((block&0xFF)<<8)`。地址是 **字地址**（芯片内字节 = 地址<<2），经 `cmd_param1` 以大端 16 位放线上。

**成功判定**（`isATCAError` 0x4376b8）：4 字节响应必须严格等于 `04 00 03 40`（常量 @文件 0x736d0，vaddr 0x4736d0）；若首字节为 4 且状态码其它值则映射 `0x01→0xD1、0x03→0xD2、0x0F→0xF4、0x11→0xF3、0xFF→0xD4，其它→0xE1`。非 4 首字节的响应（如 0x23 数据响应）不比较 CRC，直接视为成功（CRC 仅由芯片侧校验）。

**唤醒令牌**：`atwake` 0x43909c，ioctl 后延时 3 ms，read 4 字节，必须等于常量 `04 11 33 43`（@0x473720），否则 0xD0。

`atVerify`（0x43751c）本身只是构包器；`atcab_verify_extern`（0x43494c，mode=2/key_id=4）先 `atcab_challenge`（Nonce 0x16 mode3，4 字节 ok）再 Verify，成功判定 `is_verified = (status==0)`。`atCheckMAC`（0x436e84）用于 `atsha204a_watchdog`（0x42f0e8，协议命令 0x140F）的自检序列：

1. `atcab_mac(0,key0,0x55×32)` → MAC 0x08，期望 0x23；
2. `atcab_checkmac(0,0,...)` → CheckMac 0x28，期望 4 字节 ok；
3. `atcab_read_serial_number` → Read（地址 0，32B，0x23）；
4. `atcab_nonce_rand`（Nonce mode1，0x23）；
5. 本地 `atcah_nonce/atcah_check_mac` 纯软件运算（无需设备）；
6. `atcab_checkmac(mode1,key0,...)` → 4 字节 ok；
7. `atcab_release`（空操作）。

### 3.7 桩契约

见第 7 节；要点：`ioctl 0x80046b01`→0；紧随 `read(4)`→`04 11 33 43`；`write` 首字节 0x03/0x02/0x01 分别命令/Idle/Sleep；按上表返回精确长度与计数，4 字节 ok 用 `04 00 03 40`，其它按表填数据并追加正确 CRC。`Read` 锁位地址：`atcab_is_locked` 读 addr `0x15` 起 4B（zone0 取第 2 字节、zone1 取第 1 字节判定，字节==`0x55`("U") 为未锁）；`atcab_is_slot_locked` 读 addr `0x16` 起 4B 取槽位锁位。桩对这两个地址返回含 `0x55`（未锁）或非 `0x55`（已锁）的数据即可。

---

## 4. rm_ir_driver.ko

### 4.1 注册与参数

`init_module` @0x1048c [确认]：`register_chrdev_region(0x06200000,1,"gpio_ir")`（0x104bc）→ **major 98, minor 0**；`cdev_init(&cdev,&fops@0x10990)`（0x104dc）；`cdev_add`（0x104f8）；`__class_create(...,"rm_gpio_ir",0x10000)`（0x10530）；`device_create(...,"rm_gpio_ir")`（0x10564）。

模块参数 `gpio_ir_in_pin`（`__param` @0xa80，name=.rodata+0x10，`param_ops_int`，perm `0x0124`=0444，arg `.data` 默认 `0xffffffff`）。init 读该值，若 -1 则改用 GPIO 4（0x10574-0x1058C；状态置 2 在 0x1056C）。随后 `gpio_request(4)`、`gpio_direction_input`、`__kfifo_alloc(&fifo,0x20,1,GFP)`（0x105BC）、`hrtimer_init(&timer@0x10C50,1,1)`（0x10608-0x10614）、回调存 `0x10C70`（0x10618-0x1062C）。

设备状态 `DAT_00010c80` 初值 2（既非接收也非停止态）。

### 4.2 file_operations

`.rodata` 0x20 @0x10990（.rel.rodata 0x20 owner、0x28 read、0x2c write、0x40 ioctl、0x4c open、0x54 release）：

| 偏移 | 成员 | 值/行为 |
|---|---|---|
| 0x08 | read | `FUN_00010018`：fifo 空→0；否则 `__kfifo_out(fifo,user,8)`（返回 8） |
| 0x0c | write | `FUN_00010010`：ret 0 |
| 0x20 | unlocked_ioctl | `FUN_00010044` |
| 0x2c/0x34 | open/release | 0x10000 / 0x10008（ret 0） |

### 4.3 ioctl

`FUN_00010044` @0x10044 [确认]：

- `0x20005300`（START）：仅当 `state==2` 时 `state=0`、`timer.expires=8ms(0x7A1200 ns)`、`gpio_state=0`、`hrtimer_start`，返回 0；否则打印 `**IR receive already on!!**` 返回 0。
- `0x20005301`（STOP）：仅当 `state==0` 时 `state=2`、`hrtimer_cancel`，返回 0；否则打印 `**IR receive already off!!**` 返回 0。
- 其它：打印 `###Unknown command: magic 0x%02X, number %d###`，返回 -EINVAL。

### 4.4 定时器回调与 NEC 解码（`FUN_00010164` @0x10164）

hrtimer 周期：空闲 8 ms，进入电平时 140 µs（0x222E0 ns）。状态机（`DAT_00010c84`）与帧类型（`DAT_00010bf8`）[确认指令，时序单位为定时器节拍]：

- 状态 0：GPIO 读到低 → 清 0x43 字节时长数组、index=0、last=1、状态=1、帧类型=0、周期=140 µs。
- 帧类型 0（前导）：每次电平变化记为时长；当 index==2 且该时长 ∈ [0x15,0x19] → 帧类型 1（数据帧）；否则若 ∈ [9,0xD] → 帧类型 2（重复帧）；否则复位。index 递增。
- 帧类型 1（数据）：对每对（脉冲,间隔）：脉冲 ∉[1,5] 打印 `***Decode nec bit error 2! pulse_time:%d***`；间隔 ∈[1,5]→bit0、∈[7,0xB]→bit1，否则打印 `***Decode nec bit error 1! space_time:%d***`。32 位右移拼码；index≥0x43 且码≠0 时入队记录类型 1。
- 帧类型 2（重复）：入队类型 2、码 0。
- 入队：若 fifo 满（`mask < in-out`）先 `__kfifo_out(fifo,NULL,8)` 丢弃最旧记录，再 `__kfifo_in`；随后重启定时器。

记录为 8 字节：`struct { u8 type; u8 pad[3]; u32 code; }`（记录构造在 0x103D8/0x103DC：`sb type,0x18(sp)`、`sw code,0x1c(sp)`；0x103E4-0x1041C 做满丢弃+入队）。类型 1 为 NEC 数据、2 为重复。`code` 按 NEC 移入的位序存放（大端字节序），wifiapp 在 `IR_GetCode`（0x42fc94）做字节交换后校验 CRC8 并发布低 24 位。

### 4.5 应用侧

`lib_ir_init`（0x4395c0）打开 `/dev/rm_gpio_ir` 后立即 ioctl 0x20005300；`lib_ir_read`（0x43966c）`read(fd,buf,8)`；`IR_UpdateData` 把 type==1 的记录码存入 `g_ir_raw_data`，type==2 忽略。`IR_init` 在装甲/红外模块初始化时调用。

### 4.6 桩契约

创建 `/dev/rm_gpio_ir` 98:0。ioctl 0x20005300/0x20005301 返回 0（可仅记录状态）。read 从 8 字节记录队列取一条（type,code），返回 8；无数据返回 0。注入码示例：NEC 地址/命令按 32 位大端放 offset 4，type=1。

---

## 5. g_serial.ko（DJI 改版 USB gadget 串口）

### 5.1 结构与注册

不是 cdev，而是 `usb_composite_driver`。驱动对象在 `.ref.data` 0x0 @0x10790：

| 字段 | 值 |
|---|---|
| name | "g_serial"（.rodata.str1.4+0x70） |
| dev | `.data+0x7c`（device_desc，0x1073c） |
| strings | `.data+0x90`（0x10750，gadget strings 指针数组） |
| max_speed | 2（high） |
| bind | `.init.text+0`（0x101f8） |
| unbind | `.text+0`（0x10000） |

`init_module` @0x102f4 [确认] 按 `use_acm/use_obex` 选择：

| 模式 | config.label | config.MaxPower(.data+0x14) | bDeviceClass(.data+0x80) | 默认 idProduct(.data+0x86) |
|---|---|---|---|---|
| use_acm=1（默认） | "CDC ACM config" | 2 | 2 | 0xA7A4 |
| use_obex=1 | "CDC OBEX config" | 3 | 2 | 0xA9A4 |
| 皆 0 | "Generic Serial config" | 1 | 0xFF | 0xA6A4 |

随后 `config.label` 复制到 `.ref` 驱动邻接位置 0x1077c（Ghidra 解析地址；[推断] 为配置字符串关联字段）；若 `vid` 参数非 0 则字节交换写入 idVendor(.data+0x84)，若 `pid` 非 0 则交换写入 idProduct(.data+0x86)；`usb_composite_probe(&driver)`。调用点 0x10320/0x10350/0x10370（MaxPower）、0x103a4（vid）、0x10380/0x103bc（pid）。

device_desc（file 0x77c）：`12 01 00 02 | class | 00 00 00 | idVendor=0x0525 | idProduct | bcdDevice=0x1100 | iMan=0 iProd=0 iSerial=0 | bNumConfigurations=1`。

字符串表 `.data+0x90`：`usb_gadget_strings` 语言 `0x0409`，`usb_string` 三项依次为“空”、“DJI/RoboMaster MC02 Moudle v1.1”（.rodata.str1.4+0x18）、“空”，末尾 id=0 终止；bind 0x10210 调 `usb_string_ids_tab` 后把返回的 id 写入 device_desc+0xE/+0xF，并把第三 id 写到 Ghidra 解析地址 `0x106d5`（[确认 Ghidra 重定位结果；与 desc+0x10=0x1074c 不符，记录为原样，疑为 MaxPower 高字节复用或 Ghidra/编译器偏移异常]）。

bind @0x101f8：`usb_string_ids_tab(cdev, strings)`；按 use_acm/use_obex 选函数实例名 `"acm"`(0x10460)/`"obex"`(0x10464)/`"gser"`(0x1046c) 调 `FUN_00010090(cdev,name)`——其中 `usb_add_config_only(cdev,&config)`、循环 `n_ports` 次 `usb_get_function_instance(name)`/`usb_get_function`/`usb_add_function`；acm 后 `usb_ep_autoconfig_reset`；再 `usb_composite_overwrite_options(cdev,&.bss+0x2c)` 和 `_dev_info("DJI/RoboMaster MC02 Moudle v1.1")`。unbind @0x10000 反向移除全部实例。

### 5.2 模块参数（`__param` @0x64c，14 项）

`pid`(uint,0)、`vid`(uint,0)、`n_ports`(uint,0，默认 1，数据 .data+0x74)、`use_obex`(bool,0)、`use_acm`(bool,0，默认 1，.data+0x78)、`iProduct`/`iManufacturer`/`iSerialNumber`(charp,0444)、`bcdDevice`/`idProduct`/`idVendor`(ushort,0444)。后六项的初值在 `.bss`+0x2c..0x3c 的 overwrite 结构中，供 `usb_composite_overwrite_options` 使用。

`rm_init.sh:44` 以 `vid=65520 pid=8` 加载 → 描述符 idVendor=0xFFF0、idProduct=0x0008（字节交换后存 `.data` 的 F0 FF / 00 08）。

### 5.3 行为

单 ACM 端口（n_ports 默认 1），实例名 `acm`，由 `usb_f_acm`/`u_serial` 提供 `/dev/ttyGS0`；`/etc/minirc.dfl` 固定 `pu port /dev/ttyGS0`。rm_deamon 经该口与上位机通信 [推断，依据 minirc 与启动顺序]。可用 `cdc-acm` 主机栈或 QEMU USB 串口模拟；vid/pid 需按 0xFFF0/0x0008 呈现，产品串为 `DJI/RoboMaster MC02 Moudle v1.1`。

### 5.4 桩契约

QEMU 提供 USB composite ACM：VID 0xFFF0、PID 0x0008、bDeviceClass 2、iProduct 上述串；创建可读写 `/dev/ttyGS0` 并在 host 侧配对串口。无需 ioctl。

---

## 6. art.ko（ART/校准 DK 驱动）与 nart.out

### 6.1 art.ko 注册与 fops

`init_module` @0x12868 [确认]：

```
cfg_read(client0, 0xb8060090, 4, &rev)          ; 0x12888，CHIP REV ID
printk("CHIP REV ID: %x\n", rev)                ; 0x12898
__register_chrdev(0x3F,0,0x100,"dk",fops)       ; 0x11524，major 63，baseminor 0，count 0x100
__class_create(__this_module,"dk")              ; 0x11550
device_create(class,0,MKDEV(63,0),0,"dk0")      ; 0x11580
client_table 清零（_24 0x11668）
_26: dk_add_client(0, phys 0x18100000, size 0xFFFFFF, irq 0x2F, 1,0,0)   ; 0x12240
```

`.data` fops @0x34c0（0x13480 Ghidra）：owner、unlocked_ioctl `FUN_00010f14`(0x10f14)、mmap `FUN_00010e90`、open `FUN_00010e50`、release `FUN_00010e30`；read/write 为空。open 由 `i_rdev` 求 client（major 0x40 时 +4），存 `file->private_data`。exit @0x128f8。

art.ko 不依赖 ath9k（`.modinfo` 只有 `license=GPL`、`depends=`，无参数）；它直接 ioremap WLAN 寄存器窗口（0x18100000，0xFFFFFF 字节，IRQ 0x2F=47）和 SPI flash 窗口 0x50000000，绕过 ath9k 访问 MAC/BB/EEPROM 与 ART 校准区，因此 remmoveko.sh 必须先 rmmod 全部 ath 栈 [确认：remmoveko.sh 与 _26/_35]。

### 6.2 ioctl 分发表（cmd 3..0x20，30 项，`.rodata` 0x12920）

| cmd | 处理 | 结构/语义 | 返回 |
|---|---|---|---|
| 3,4,0xE | 0x11158 | 仅 copy_from_user 12B `{u32,u32(4),u32}`；无设备动作、不回写（nart 用作 PCI 配置读写，恒判失败） | -1（拷贝成功）/-EFAULT |
| 5 | 0x11198 | 0x44B 事件 `{u32 num; ...}` → createEvent/pushEvent | 0 或 -1/-EFAULT |
| 6 | 0x1127c | 弹出事件，0x44B 回用户 | 0x44 |
| 9 | 0x11358 | 20B `{zone,off,len,unused,out[4]}` → `_12` 读配置区字节（≤4） | 0x14 |
| 0xA | 0x113c8 | 20B `{zone,off,len,unused,userptr}` → kmalloc/copy/`_37` 写 CFI | 0 或错误 |
| 0xC | 0x11058 | 12B `{u32 va; u32 2; u32 out}` → `out=*(u32*)va`（cfg_read） | 0xC |
| 0xD,0xF | 0x1100c/0x110c | 12B `{u32 off; u32 1; u32 out}` → 读 KSEG1 `0xB80E0000+off` | 0xC |
| 0x10 | 0x110c0 | 12B `{u32 va; u32 4; u32 val}` → `*(u32*)va=val` | 0/-1 |
| 0x1F | 0x10f84 | `*arg=0x10002`（驱动主/次版本 1.0/2） | 0 |
| 0x20 | 0x10fac | get_client_info，0x50B（寄存器/内存物理、虚拟地址、范围、irq） | 0 |
| 其它 | 0x114b4 | printk `DK::Unreconginzed ioctl command %d` | -1 |

未对齐用户指针返回 `-EFAULT`(0xfffffff2)。mmap（0x10e90）把预注册客户端内存映射给用户（`remap_pfn_range`，带 cached 标志修正）。

### 6.3 CFI/校准区

`_35` @0x10444 ioremap 0x50000000（SPI flash 窗口）、CFI 探测（"QRY"），把最后两个 4 KiB 擦除块设为配置区（zone0=base、zone1=base+0x1000，`DAT_00013650/58`）。`_12` 读 config 字节（zone 0/1/2），`_37` @0x10aa0 对差异字节先读取三区全量 → 组装 → `FUN_00010000` 分块写回。`_17`@0x10d3c = `_35(0x50000000,0,0x1000,0x1000)`；静态扫描未发现 `jal/j`/指针引用（[推断] 由未解析初始化路径或外部逻辑触发；ioctls 9/0xA 依赖其置位的 `DAT_00013648`）。

### 6.4 /dev/caldata 与 mtd4

- `/dev/caldata` = 块设备 **31:4**（`rootfs_dump/.../dev/caldata` brw-r--r-- 31,4；即 `mtdblock4`）。mtd4 为 `art` 分区：flash 偏移 `0x000000ff0000`、大小/擦除 0x10000（`device_flash/.../system.txt`、`metadata.txt`），字符节点 `mtd4` 90:8。
- ART 镜像偏移 0x1000 处即 ASCII 校准载荷（`MI124-026-D2893` 等）。
- `/dev/caldata` 由内核 mtdblock 提供，不属 art.ko；nart.out 直接 open/lseek/read/write/close，偏移上限 0x4000。

### 6.5 nart.out（NART RF 校准控制台）

静态 MIPS BE，入口 0x400530，无节头，libc 以原始 syscall 编号调用（ioctl=0xFD6、lseek=0xFB3、open/read/write/close 0x170/0x160/0x150/0x190 系列）。

- `main` @0x400210：默认日志 `nart.art`；参数 `-console`、`-help`、`-port N`、`-instance N`、`-log file`、`-start file`；无 `-console` 时默认实例端口 0x956/0x957（2390/2391），进入 `FUN_0042fdec` 状态机控制台循环。
- DK 设备层：open `/dev/dk0`（flags 0x12 = O_RDWR|O_SYNC），ioctl `0x1F` 取版本（判定高 16 位==1；`art.ko` 返回 0x10002），ioctl `0x20` 取 client_info（0x50B）并 `mmap` 寄存器/内存；已确认使用的命令为 `3/4/5/0xC/0xF/0x10`（事件与寄存器/全地址读写），`6/9/0xA/0xD` 为表内对应功能 [推断其亦被使用]。
- caldata 层：`FUN_00405bf0`/`FUN_00404f50`/`FUN_00465f18`/`FUN_004046a0` 等以 open("/dev/caldata",2)+lseek+write/read 实现；整体校准块写偏移 `_DAT_00876278*0x4000+0x1000`（该 BSS 变量默认 0 → 0x1000），单字节读写限制 `<0x4000`；失败打印 `Could not open flash`。`FlashCal = %d`（`FUN_00404be8` 置 `_DAT_005dede0=2`）选择后端：值 2 走 `/dev/caldata` 直接读写，其它值走 DK/HAL 包装（`FUN_00462f34/FUN_00462fe8` 等）。相关字符串 vaddr：`/dev/caldata` 0x4A37D8、`Could not open flash` 0x4A37E8、`FlashCal = %d` 0x4A3860、`Calibration information read from flash.` 0x4D3920、`bad read from eeprom address %x` 0x4D9470。
- 控制台命令名（.rodata ~0xD97xx/0xD7xxx）：`rr/rw`（寄存器）、`fr/fw/fl`（字段）、`cr/cw`（PCI 配置）、`mr/mw`（内存）、`er/ew`（EEPROM）、`sr/sw/sl`（sticky）、`tgr/tgw`（TX 增益表）、`erase/exit/help/hello/tx/rx/carrier/pause/load|attach/unload|remove|detach/reset/restore/cal/boot/check/set/get/setTP/getTP/log/channel/noisefloor|nfg/targetPower/start/stop/template/errors/version`。
- `/art/remmoveko.sh`：killall wpa_supplicant/udhcpc/hostapd/udhcpd/wifiapp/nart.out，rmmod ath6kl_usb/ath9k/ath9k_common/ath9k_hw/ath/mac80211/cfg80211/compat，insmod /art/art.ko，sleep 2，后台运行 `/art/nart.out -console`。即 ART 校准期间独占 WLAN。
- `/art` 目录内容（jefferson 提取）：`art.ko`（23152 B，DK 驱动）、`nart.out`（1895796 B，NART 控制台）、`remmoveko.sh`（308 B）。

### 6.6 桩契约

若需跑 nart：提供 `/dev/dk0` 63:0（ioctl 0x1F→0x10002，0x20→合理 client_info，mmap 窗口可读写，9/0xA 配置区收发），并提供 `/dev/caldata` 31:4 由 64 KiB mtd4 镜像（内容取自 `device_flash/.../04_mtd4_art.bin`）支撑，open/lseek/read/write/close 直通该镜像。`rm_init.sh` 主机模式分支会执行 remmoveko.sh，故 QEMU 需能加载 art.ko 并允许 nart 运行；wifiapp 主链路本身不依赖 art.ko。

---

## 7. 最小桩契约（LD_PRELOAD / QEMU）

### 7.1 用户态 LD_PRELOAD（wifiapp）

- `open("/dev/rm_oled",2)`、`/dev/rm_atsha204a`、`/dev/rm_gpio_ir` 返回伪 fd；`close` 不释放全局状态。
- rm_oled：`write(fd,fb,1024)` 保存 1024B 帧并标记刷新（可 dump PPM）；单字节 `'U'` 走初始化+全亮；`read` 回全 0 帧；ioctl `0x20006b00/01/02/03` 按 2.6；渲染以 write 刷新为准。
- rm_atsha204a：
  - ioctl `0x80046b01` → 0；随后 `read(fd,buf,4)` → `04 11 33 43`。
  - `write`：字节 0=`0x03`（或 `0x02` Idle、`0x01` Sleep）；`0x03` 时下一字节为 count、再下一字节为 opcode；返回 0（与驱动一致）。
  - `read(len)`：按第 3.6 表生成 `count|data|crc`，其中 4 字节成功响应为 `04 00 03 40`；数据类响应 count 取期望 rsp_size（0x23/0x4B/0x43/7 等），CRC-16 poly 0x8005（MSB 先行）覆盖 count 起至数据末，低字节在前。Read 字地址 `0x15`（字节 0x54-0x57；zone0 判字节 0x57、zone1 判 0x56）与 `0x16`（字节 0x58-0x5B 的槽位锁位）：相应字节 `0x55`=未锁、非 0x55=已锁。串号字地址 0 返回固定 9 字节（如 `01 23 45 67 89 AB CD EF 01`）+填充到 32；read 返回请求长度 len。
  - 对 `atcab_verify_extern/atVerify`（0x45）与 `atCheckMAC`（0x28）只需 4 字节 ok；watchdog 序列按 3.6 全部成功。
- rm_gpio_ir：ioctl `0x20005300/0x20005301` → 0；`read(fd,buf,8)` 从注入队列返回 8B 记录（type=1, code BE@+4；或 type=2 重复）。
- 调试文件：在宿主或 QEMU rootfs 布置 `/sys/kernel/debug/rm_debugfs/reg/host_mode`=`0`。

### 7.2 QEMU 内核设备

| 对象 | 编码 | 必须实现 |
|---|---|---|
| debugfs | 路径 | `rm_debugfs/reg/host_mode`（0400，u32 文本 0/1） |
| rm_oled | char 260:1 | read/write/ioctl 按第 2 节；帧可导出 PPM |
| rm_atsha204a | char 261:1 | 按 7.1 的 ATSHA 行为 |
| rm_gpio_ir | char 98:0 | 按 7.1 的 IR 行为 |
| ttyGS0 | USB ACM | VID 0xFFF0/PID 0x0008/产品串 DJI/... |
| dk0（可选） | char 63:0 | 0x1F=0x10002；0x20 client_info；mmap；9/0xA；其它返回 0/-1 |
| caldata | block 31:4 | 64 KiB ART 镜像直通 |

---

## 8. 地址 → 证据附录

| 模块 | 地址/偏移 | 证据 |
|---|---|---|
| rm_debugfs | file 0xF0-0x14B | `.rodata.str1.4`："rm_debugfs module init"、"rm_debugfs"、"reg"、"host_mode"、"host_mode:%d"、"…exit"（`excerpts/rm_debugfs/strings.txt`） |
| rm_debugfs | 0x10000-0x1009C | init：printk、两次 debugfs_create_dir、寄存器读/异或/取位、debugfs_create_u32、printk；`.rel.text` 0x18-0x88 对应 relocate 这些调用（`relocs.txt`） |
| rm_debugfs | `.bss` +0/+4/+8（Ghidra 0x10280/0x10284/0x10288） | host_mode / reg_dir / rm_debugfs_root（`readelf -x .bss` 大小为 0x10；.rel.text 0x40/0x50/0x78 引用） |
| rm_debugfs | 0x100A0 | cleanup：仅 printk exit（反编译 `000100a0_cleanup_module.c`） |
| rm_oled | `.data+0x6C/+0x70` = 1/0x104 | `readelf -x .data`：`0x6c=1,0x70=0x104`；init 0x108D0-0x108E4 组 devnum |
| rm_oled | 0x108F4 / 0x10910 | `jal register_chrdev_region` / `alloc_chrdev_region`（DumpInsn） |
| rm_oled | 0x10954/0x10964/0x10980/0x109D0 | cdev_init(fops 0x10FA0)/cdev_add/__class_create("rm_oled")/device_create |
| rm_oled | .rel.data 0x8,0xC,0x20,0x2C,0x34 | fops：read 符号 0x10、write 符号 0x4D4、ioctl .text 0x658、open .text 0、release .text 8 |
| rm_oled | 0x10010/0x104D4 | read/write 反编译与原始指令（`excerpts/rm_oled_driver/00010010_*.c`、`000104d4_*.c`） |
| rm_oled | 0x10658-0x107B8 | ioctl 四条命令与未知命令分支（`00010658_*.c`） |
| rm_oled | 0x10148/0x101D4/0x10280/0x102F4/0x105D4 | WriteByte/RefreshGram/Clear/初始化序列/DrawPoint |
| rm_oled | `.rodata` 0xBE0（文件） | 符号 LOGO_BMP，1024 字节（`readelf -sW` 第 17 项） |
| rm_oled | `.init.data` 0x1060 | GPIO 表 {oled_clk,1},{oled_sdi,0},{oled_dc,2},{oled_rst,3},{oled_cs,17}（`readelf -x .init.data`，重定位至字符串 0xB78/0xB84/0xB90/0xB98/0xBA4） |
| rm_atsha | `.data+0x6C/+0x70` = 1/0x105 | 主 261 次 1（`readelf -x .data`） |
| rm_atsha | 0x10634/0x10650/0x10694/0x106A4/0x106C0/0x10710 | register_chrdev_region/alloc_chrdev_region/cdev_init/cdev_add/__class_create/device_create 序列（DumpInsn） |
| rm_atsha | 0x10010/0x10070/0x100D0/0x1011C/0x102B0 | START/ACK/STOP/发字节读 ACK/读位 |
| rm_atsha | 0x10214/0x10364/0x10444 | write/read/ioctl 全函数（`excerpts/rm_atsha204a_driver/*.c`） |
| rm_atsha | `.rel.data` 0x8/0xC/0x20/0x2C/0x34 | fops read 0x364、write 0x214、ioctl .text 0x444、open 0、release 8 |
| rm_ir | 0x104BC | `register_chrdev_region(0x06200000,1,"gpio_ir")`（`li a1,1` 在 0x104A8） |
| rm_ir | `.rodata` 0x9D0 | fops：owner @0x9D0、read 加数 0x18、write 0x10、ioctl 0x44、open 0、release 8（`.rel.rodata`） |
| rm_ir | 0x10018/0x10044/0x10164 | read 取 fifo、ioctl、定时器回调（`excerpts/rm_ir_driver/*.c`） |
| rm_ir | `__param` 0xA80/`.data` 0xA90 | gpio_ir_in_pin，param_ops_int，perm 0444，默认 -1 |
| g_serial | Ghidra 0x1073C（`.data+0x7C`） | device_desc：`12 01 00 02 00 00 00 00 25 05 00 00 00 11 00 00 00 01`（`readelf -x .data`） |
| g_serial | Ghidra 0x10750-0x107BC（`.data+0x90..0xBC`） | gadget strings/描述符 id 及 label 写入点（`DataRef.java` 输出） |
| g_serial | `.ref.data` 0x0-0x18 | 驱动：name "g_serial"(0x510)、dev .data+0x7C、strings .data+0x90、max_speed 2、bind .init.text+0、unbind .text+0（`relocs.txt` 0x0/4/8/0x14/0x18） |
| g_serial | 0x102F4/0x101F8/0x10090/0x10000 | init/bind/配置助手/unbind（`excerpts/g_serial/*.c`） |
| g_serial | `__param` 0x64C | 14 项参数名/ops/perm（`readelf -x __param`） |
| art | `.data` 0x34C0 | fops：ioctl .text 0xF14、mmap 0xE90、open 0xE50、release 0xE30（`.rel.data` 0x20/0x28/0x2C/0x34） |
| art | 0x11524/0x11550/0x11580 | `__register_chrdev(0x3F,0,0x100,"dk")`/class "dk"/device "dk0" |
| art | `.rodata` 0x12920-0x12998 | 30 项 ioctl 跳表（`.rel.rodata` 30 条 .text 重定位） |
| art | 0x10F14 | ioctl 调度与 3/4/5/6/9/0xA/0xC/0xD/0xE/0xF/0x10/0x1F/0x20 分支 |
| art | 0x12868/0x128F8 | init/exit（DumpInsn、`excerpts/art/00012868__25.c`、`000128f8__4.c`） |
| nart | 文件 0xA37D8/0xA37E8 | "/dev/caldata"、"Could not open flash"（vaddr 0x4A37D8 等） |
| nart | 0x400210 | main：argv 解析（`-console/-help/-port/-instance/-log/-start`），`excerpts/art/nart_main.txt` |
| nart | 0x47C294/0x47C3CC | open "/dev/dk0"、ioctl 0x1F/0x20 与 mmap（`nart_dk.txt`、`nart_ioctls.txt`） |
| nart | 0x405BF0/0x404F50/0x465F18 | caldata open/lseek/write/read 路径（`nart_caldata.txt`） |

---

## 9. 关键常量速查

- ATSHA 写地址 0xC8、读地址 0xC9；wake 脉冲 80 µs；唤醒令牌 `04 11 33 43`；成功响应 `04 00 03 40`；CRC-16 poly 0x8005（MSB 先行，初值 0）。
- OLED：GPIO clk=1/sdi=0/dc=2/rst=3/cs=17；命令 0x20006B00..03；帧 1024B 列-页交错 `fb[x*8+page]`，bit=y&7；刷新三命令 `0xB0|page,0x10,0x02`。
- IR：GPIO 4，`hrtimer(CLOCK_MONOTONIC,REL)` 8 ms/140 µs，记录 `{u8 type;u8[3];u32 code}`，ioctl 0x20005300/0x20005301。
- host_mode 路径 `/sys/kernel/debug/rm_debugfs/reg/host_mode`，0400，值 0=设备模式。
- g_serial：VID 0xFFF0、PID 0x0008、产品串 `DJI/RoboMaster MC02 Moudle v1.1`、`/dev/ttyGS0`。
- art：major 63（0x3F）count 0x100 name "dk"、节点 `dk0` 63:0；ioctl 0x1F=0x10002；配置区最后两个 4 KiB 块；`/dev/caldata` 31:4。
