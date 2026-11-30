# MC02 一次性维护部署

这是独立于 dumper 的 USB 升级安装包，不包含文件导出协议，也不覆盖 `wifiapp`、`appmd5`、`param.dat`、错误码表或无线驱动。

## 生命周期

| 动作 | USB 升级后 | 以后每次开机 |
| --- | --- | --- |
| 安装/更新公钥、工具、默认 Wi-Fi 配置 | 执行一次 | 不执行 |
| 将 root 密码设为 `123` | 执行一次 | 不重复修改 |
| 启动 SSH | 复用现有服务；没有监听时校验配置后启动 | 保留设备原厂 SSH 启动方式 |
| TCP 60012 无认证 shell | 启动一次；退出后不拉起 | 不启动 |
| 尝试连接默认 Wi-Fi | 本次启动周期检查一次 | 检查一次 |

**开机默认尝试 `RMDump`，但主程序优先。** 已关联、已有地址，或存在无线/DHCP/AP 管理进程时跳过，包括厂商的虚构占位 SSID；未知状态也跳过。脚本不会结束已有进程、卸载驱动、覆盖 `/tmp/RM-wpa.conf` 或抢回网络。因此主程序已管理无线时，本包不会保证最终连接到 `RMDump`。

真机 `rm-mc02` 已确认使用设备现有的开机 Wi-Fi 配置可以自动连上 `RMDump`。

Wi-Fi 检查等待同一个 `wifiapp` 进程连续存在 5 秒，再等待 30 秒初始化。等待应用最多 120 秒，超时只跳过连网，不影响 SSH/TCP 服务。进程存在不能证明屏幕已刷新，仍需真机验收。无管理进程时，启动独立 supplicant 和 DHCP；AP 不可达不会阻塞安装。后续重连由 supplicant 完成；厂商停止它后，本包不重新拉起。

安装器为原厂 `rm_delay_init.sh` 增加精确标记的 **Wi-Fi-only** 启动入口，并替换先前的 `rmd-autowifi` 精确两行代码块。其他启动命令保持原样。原厂 `sshd_init.sh` 不修改。

## 构建

在 `rebuild_mc02/` 下执行：

```sh
bash scripts/build_maintenance.sh
# 或显式指定公钥及 SSID：
bash scripts/build_maintenance.sh --pubkey /path/to/id_rsa.pub --ssid RMDump
```

默认公钥取 `ssh -G rm-mc02` 中已有 IdentityFile 对应的 `.pub`；缺失会报错，不生成客户端密钥、不读取私钥。公钥按类型和密钥内容去重追加，保留已有授权和选项。

安装时将 root 密码设为 `123`，使用设备已有的 MD5-crypt 格式；更新 root 密码及 shadow 的改密日期，保留其他账户和公钥。无 RTC 时改密日期至少为 1，避免原厂日期 0 被解释为“下次登录必须改密”。密码文件一起备份、一起回滚。不修改 SSH 的密码认证策略，能否通过 SSH 使用密码仍取决于原厂配置。

Wi-Fi 参数使用 `RMD_SSID`、`RMD_PSK`，空值时默认分别为 `RMDump`、`12345678`；`--ssid` 优先于环境变量。支持 8–63 字节口令或 64 位十六进制 PSK。SSID 以十六进制写入配置，口令在构建端派生为 WPA PSK，不做 shell 插值。需要自定义口令时通过环境传入；构建日志不打印它。

构建使用仓库内 OpenWrt MIPS 大端/uClibc 工具链。socat 固定为 1.8.0.3，从 Debian 上游源码镜像下载，校验 SHA-256：

```text
01eb017361d95bb3a6941e840b59e4463a3fabf92df4154ed02b16a2ed6a0095
```

关闭 OpenSSL、readline 和 libwrap，工具静态链接；默认 `SOURCE_DATE_EPOCH=0`。源码归档缓存于 `build/maintenance/vendor/`，后续构建可以离线执行。归档携带 socat 的 COPYING，缓存中保留对应源代码。

产物：

```text
build/maintenance/FQ1702_MC02_v07.00.00.18_Maintenance.encx
build/maintenance/manifest.json
```

包内三个文件为安装脚本、静态启动器、工具/配置 tar.gz，沿用 MC02 的 32 字节表和外层加密格式。构建会复解并逐字节检查内容。包包含 Wi-Fi 派生密钥，产物权限为 `600`，不要将其当作不含凭据的通用固件发布。

## 安装与连接

本项目的构建和测试不会自动刷机。确认设备型号后，在 RMTool 中通过 USB 选择 Maintenance 包。安装器在设备文件系统中检查空间、校验载荷、暂存文件、备份旧文件，再提交更改。

启动器关闭所有继承的非标准文件描述符，重定向标准输入输出、解除信号屏蔽并脱离会话。后台任务等待安装进程及其 start time 对应的进程消失后才执行，不继承 loader 的串口、USB、UDP 或 IPC socket。安装器不等待 Wi-Fi，不调用 `reboot`。

连接示例（地址以实际 DHCP 地址为准）：

```sh
ssh rm-mc02 'uname -a'
printf 'uname -a\nexit\n' | nc DEVICE_IP 60012
```

TCP 60012 按要求提供**无认证、明文、root 权限的命令 shell**，最多同时执行 4 个会话；完整终端使用 SSH。端口被其他进程占用时记录 `port_in_use`，不会结束占用者。60010/60011 不使用，不管理旧 dumper 进程。

## 第二路 USB 维护终端

`usb-gadget.sh` 和 `usb-console.sh` 是独立的设备端工具。前者适合在开机时替换原厂加载 `g_serial` 的位置，须保留前面的 `ci_hdrc`、`libcomposite` 和 `usb_f_acm` 模块加载，并在脚本失败时继续执行原来的 `g_serial` 加载。它使用已在真机验证的 `FFF0:0008` 和 `EF/02/01`，将两组 ACM 按 RMTool、维护的顺序加入同一 USB 配置。Windows 下接口 ID `MI_00` 对应 RMTool，`MI_02` 对应维护终端。

已经有 `/dev/ttyGS1` 时，可以在升级完成后通过设备上的 root 会话运行：

```sh
sh /path/to/usb-console.sh
```

脚本用 `/tmp` 中的临时副本覆盖当前启动周期的 `/etc/inittab` 视图，并通知 BusyBox init 重新读取。打开第二个 COM 口并按回车即可进入免登录 root shell。重启后挂载消失，init 重新读取设备原有的 `inittab`。已经有终端配置时脚本会保留它。只有 `ttyGS0` 的设备需先通过开机配置启用双 ACM，运行中卸载 `g_serial` 曾在真机上卡在内核中。

## 状态、备份与回退

设备运行文件位于 `/etc/rm-maint/`。公钥位于 `/root/.ssh/authorized_keys`，默认 Wi-Fi 配置位于 `/etc/rm-maint/wpa.conf`。

```sh
cat /tmp/rm-maint/*.status
cat /tmp/rm-maint/backup.path
cat /tmp/rm-maint/install.log
cat /tmp/rm-maint/launcher.log
```

SSH、TCP、Wi-Fi 分别记录状态及日志；`connection_requested` 仅表示已请求连接，不表示关联和 DHCP 已成功。应用等待超时为 `app_timeout`；已有管理进程为 `skipped_manager_present`。

安装的可捕获错误会恢复维护目录、SSH 授权目录、root 密码文件和启动脚本。原文件保留在 `/etc/rm-maint-backups/<build-id>.<pid>/`；每次部署保留独立备份，不自动删除。空间不足时提前失败。

人工回退时先记录 `backup.path`，检查其中的 `rm_delay_init.sh`、`ssh/` 和 `maintenance/`：

1. 用备份的启动脚本原子替换当前 `rm_delay_init.sh`，撤销本次 Wi-Fi 开机入口。首次部署的备份可能包含此前的旧 `rmd-autowifi` 入口，应按实际需要保留或移除那一段。
2. 恢复备份的 `ssh/`、`maintenance/`；相应目录不存在表示部署前没有该目录。按 `password-path` 将 `password-file` 恢复到原密码文件。若需保留以后另加的公钥或账户变化，应先合并，勿直接覆盖。
3. 若需要结束本次服务，只根据 `/tmp/rm-maint/*.pid` 中的 **PID 和进程 start time** 核对并结束本包启动的进程，不能使用 `killall`。复用的 SSH 不属于本包，不能结束。当前 SSH 会话依赖的服务应最后处理。

这些步骤不会自动执行，也不需要重启主程序。跨目录安装不是断电事务：突然掉电或 `SIGKILL` 无法触发 shell 回滚，需用保留的备份恢复。恢复不完整时状态为 `failed_rollback_incomplete`，不要仅凭 RMTool 的成功提示判断安装结果。

## 验证

```sh
python3 scripts/test_maintenance.py
python3 scripts/test_maintenance_network.py
```

第一组使用临时根目录和模拟无线工具，验证安装、失败回滚、密钥保留、封装、Wi-Fi 避让和 native/MIPS 启动器的句柄释放。所有真实无线命令均被隔离替身替代。

第二组使用 bwrap 的独立文件系统、PID 和网络命名空间，运行真实 OpenSSH 与 QEMU 下的目标 MIPS socat；验证免密远程命令、四会话限制、重复安装、端口占用及开机仅执行 Wi-Fi。仅使用临时测试密钥，不监听宿主网络，也不访问设备。非特权 namespace 中 SSH 使用映射用户及 22222 端口，无应用的 120 秒等待缩短至 3 秒；这些仅是测试夹具替换，不改变生产配置。

真机验收尚需分别覆盖在线、离线 USB 升级，检查 `wifiapp` 恢复、屏幕刷新、正常通信；随后重启，确认默认 Wi-Fi 检查执行而新增 TCP shell 不自启。检查与启动无线之间没有厂商提供的共享锁，因此仍有很小的并发启动窗口，不能将本地测试等同于绝对无干扰的真机保证。
