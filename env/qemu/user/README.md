# MC02 用户态 QEMU 全链路仿真

目标：在**未修改固件**的前提下，用真实 rootfs dump 启动真实的 `rm_deamon` 与 `wifiapp`，并驱动其串口、UDP、IR、OLED、ATSHA 接口；用于升级协议、启动闸门与业务路径验证。

入口：`env/qemu/user/qemu_full.sh`。判定：所有 mandatory 检查通过时退出码 0 并打印 `RESULT: PASS`。

## 架构

```
host shell
 └─ unshare -r -m -p --fork            # 私有 user/mount/PID 命名空间（无 sudo）
     └─ chroot build/env/qemu-user/rootfs       # 真实 dump rootfs 作为 /
         ├─ /proc（新 proc）、/dev（devtmpfs）、PTY 串口、/out 日志
         └─ qemu-mips -L / -strace /usr/bin/rm_deamon
             ├─ DT_NEEDED 注入的 MIPS guest stub（/stub/libmip_stub.so）
             └─ system()/binfmt 启动 /usr/bin/wifiapp（同样加载 guest stub）
```

关键约束与对策：

- qemu-user 8.2 对内联 syscall 实现 guest 调用，宿主 `LD_PRELOAD` 看不到 guest 的 `open/ioctl`；且 qemu 对未知 MIPS ioctl 直接 ENOTTY 从不转发。因此设备桩必须**在 guest 侧**：`scripts/rm_guest_stub.c` 由 `gen_guest_stub.py` 以 DT_NEEDED 方式注入所有 guest ELF（ld-uClibc 忽略 LD_PRELOAD）。
- 设备语义：`/dev/rm_oled`（1024 B 页帧、SSD1306 初始化/LOGO/背光 ioctl、PPM 导出）、`/dev/rm_atsha204a`（CryptoAuth 包解析、CRC16 0x8005 混合位序、分区/锁/NONCE/MAC/CheckMAC/Verify 成功路径、wake `04 11 33 43`）、`/dev/rm_gpio_ir`（8 B NEC 记录 FIFO + start/stop）、debugfs `host_mode`、GPIO sysfs、`/dev/caldata`（ART 镜像直通）、tty 透传、wlan0 ioctl、`192.168.1.2`→`127.0.0.1` 重写。
- 串口：socat 两对 PTY；guest `/dev/ttyATH0`、`/dev/ttyGS0` 为指向从端的 symlink；host 测试端由 `serial_loader.py` 发标准 0x80 帧并解析回帧。
- 网络：宿主监听 127.0.0.1:62101/62222 捕获 loader/app 的固定回包（cy 命令 0x0080/0x140f/0x1502）；`feed_frame.py` 向 60000/60001 注入帧。qemu-user 无 slirp，故 loader 副本内 `192.168.1.2` 被等长替换为 `127.0.0.1`（appmd5 只覆盖 wifiapp，loader 可改）。
- WiFi 状态：真机 wifiapp 用 `WIFI_GetCurConnSsidType()`（guest VA `0x48a054`）门控收发。仓库内放置假 `iwinfo`（输出 Link/Signal/SSID/Bit Rate），另以 `net_up.py` 在运行期把该全局置 1 兜底。
- 私有 PID 命名空间必需：否则 loader 的 `ps|grep wifiapp` 会看到宿主上其它进程/僵尸而不再拉起应用。
- 超时/清理：每次运行重建 `build/env/qemu-user/rootfs` 与 `build/env/qemu-user/qemu_out`，按进程组清理；僵尸不计。

## 前置

- Linux x86_64、`qemu-user` 8.2（`qemu-mips`）、binfmt_misc 已注册 `qemu-mips`、`socat`、`python3`、`gcc`、docker（仅用于以 root 复制 dump 的设备节点）。
- dump：`env/firmware/rootfs_dump/20261130-175320`、`env/firmware/device_flash/20261201-041652/04_mtd4_art.bin`、JFFS2 恢复的 `env/firmware/rootfs_recovered/art`。

## 运行

```
bash env/qemu/user/tools/make_full_rootfs.sh          # 可重复重建 build/env/qemu-user/rootfs（含假 iwinfo、/art、caldata）
bash env/qemu/user/qemu_full.sh --timeout 45    # 全链路；RESULT: PASS
bash env/qemu/user/qemu_full.sh --no-net --no-serial --timeout 20   # 仅启动/设备
```

日志：`build/qemu_full.log`（QEMU_STRACE）、`build/env/qemu-user/qemu_out/{qemu_stub.log,serial.log,status_*.log,oled.ppm}`。`--stub-log` 打印桩日志尾部。

## 用例与判定（`--timeout 45`，2026-12-01 实测）

`RESULT: PASS`，20 PASS / 0 FAIL / 3 WARN：

- loader：appmd5 闸门、`bootloader_destory begin/ok`、`mointor_create ok`、无 uncaught、`/tmp/rm_deamon.server`。
- app：`/tmp/rm_deamon.client`、进程存活、执行成功、60000/60001 bind。
- 协议：UDP 60000 0x80 → 62101/62222 捕获回包；0x140f ATSHA 查询 → 捕获回包；串口 0x80 → 解析回帧；串口 0x82 探针已发。
- 设备：IR 注入并 read 8；OLED 帧写入/PPM/ioctl；ATSHA 出现 MAC/CheckMAC/Verify 操作（实测 12 次）。
- WARN：未跑完整升级会话，因此无 0x1502 状态帧；无会话的 0x82 无 ack。

## 已知差距

- wpa_supplicant/nl80211 仍失败（假 iwinfo 绕过）；真实关联/RF 不在用户态仿真范围。
- 无 slirp：固定目的地址依赖 loader 补丁与捕获；app 的 Wi-Fi 对端语义仅以回环代替。
- 升级会话（0x86→0x82×N→0x83）尚未纳入本脚本（loader 报告自带的 `app/analysis/loader/tools/` 已单独实测通过）。
- qemu-user 的进程为宿主进程，PID/线程可见性与真机不同；`ps` 依赖私有 PID 命名空间。
- `rm_supervisor.c`/`rm_devstub.c` 是早期的 seccomp/host-LD_PRELOAD 变体，当前主路径是 guest stub。

## 复现证据

- PASS 运行日志：`/tmp/qf11.log`、`/tmp/qf12.log`（本机临时；核心片段在 `build/env/qemu-user/qemu_out/`）。
- 样例 stub 证据：`oled frame 1024 B`、`atsha op=28/08/45`、`ir read 8`、`RX 5a...cmd 0x80`。
