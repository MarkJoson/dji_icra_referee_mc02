# 工作区清单（2026-12-02）

设备：RoboMaster MC02（DJI `DJI-RM-WIFI-v2`，Atheros AR9342 rev3 / MIPS 74Kc，
Linux 3.10.49，OpenWrt r48549）。全部结论来自只读设备全片 dump。

## env/ — 环境层（1.2G）

| 路径 | 内容 | 大小 |
|---|---|---|
| `env/firmware/` | 只读固件：mtd0–mtd5 分区、两份 rootfs dump、JFFS2 恢复树、golden 包与 ABI 参考 | 132M |
| `env/qemu/system/` | ar9342 整机模型：权威 QEMU 8.2.2 源码、内核/uboot ELF、flash 软链、initramfs、回归脚本 | 1.1G |
| `env/qemu/user/` | qemu-user harness：真实 rootfs 组装、guest/host stub、fixtures、最小 rootfs 与协议工具 | 4.3M |
| `env/analysis/` | 内核与 U-Boot 解压产物、反编译摘录、Ghidra 输出、报告 | 46M |

`env/firmware/` 目录说明见 `env/firmware/README.md`。`env/qemu/system/src/qemu-8.2.2/`
是当前权威源码（含 `hw/mips/ar9342.c` 与三处构建接入），修改集快照在
`manifests/pre-qemu-mods.patch`；早期 `ar9342-qemu-8.2.2.patch` 仅供历史参考。

## app/ — 应用层（11M）

| 路径 | 内容 |
|---|---|
| `app/CMakeLists.txt`、`app/cmake/` | 主工程构建配置与 MIPS 交叉工具链 |
| `app/src/`、`app/include/`、`app/tests/` | wifiapp 源码、头文件及 Host 单元测试 |
| `app/legacy/{src,include,scripts}/` | Ghidra 重建参考快照，含聚类容器、映射表、构建头、重建与 ABI 工具 |
| `app/docs/` | `NAMING.md`、`CLUSTERS.md`、`WAVE2_BRIEF.md`、`UPGRADE_CHAIN.md` |
| `app/analysis/loader/` | `rm_deamon` 启动/升级链报告、反汇编摘录、实测 harness |
| `app/reference/decomp2_ghidra.tar.gz` | 原始 Ghidra 参考树（1019 个 `.c` + `index.tsv`） |
| `app/experiments/` | 维护包、dump 包、USB-NCM 实验的交付物与源码 |
| `app/golden -> ../env/firmware/app_pkg/golden` | 只读 golden 别名 |
| `app/STATUS.md` | Ghidra 重建状态与闸门记录 |

## tools/ — 工具层（616M）

| 路径 | 内容 |
|---|---|
| `tools/toolchain/sdk/` | OpenWrt 14.07 ar71xx SDK（GCC 4.8.3 Linaro、uClibc 0.9.33.2） |
| `tools/toolchain/sdk.tar.bz2` | 固定版本归档，可重建 `sdk/` |
| `tools/host/debs/` | qemu-system-mips / gdb-multiarch / binutils / vgabios 的 .deb |
| `tools/host/usr/` | 上述 deb 的解包树（stock qemu、交叉 binutils、gdb） |
| `tools/re/ghidra_env.sh` | JAVA_HOME/GHIDRA/PROJ（PROJ 现在按脚本位置相对推导） |
| `tools/re/ghidra/projects/` | `mc02` 与 `RM_*` Ghidra 工程 |
| `tools/selftest/` | 工具链 hello-world 自检源码与二进制 |

## 共享区

- `bin/build-app` 构建 `build/app/{host,mips}/wifiapp_v2`。`bin/test-app` 运行
  Host 单元测试和 QEMU MIPS smoke。
- `build/env/qemu-user/`（50M）：组装后的真实 rootfs、qemu_out、sysctl、stub。
- `logs/legacy/qemu-system/originals/`（4.8M）：三份旧 QEMU 整机日志的 gzip 基线。
- `manifests/`（101M）：固件/构建哈希、迁移操作日志、迁移前树快照、文本/Ghidra/
  固件备份归档、QEMU 修改集补丁与哈希。

## 固件来源

`env/firmware/device_flash/20261201-041652/` 由 ssh 经 `/dev/mtdNro` 抓取，
按 mtd0–mtd5 顺序拼接为 16 MiB 全片；`MANIFEST.txt`/`metadata.txt` 记录分区表、
md5/sha256、bootargs 与 U-Boot env。`05_mtd5_firmware.bin == mtd2 + mtd3`。
两份 `rootfs_dump/` 是设备运行时的 `/` 快照；`rootfs_recovered/` 是 mtd3 的
JFFS2 恢复树。

## 迁移留证

- `manifests/firmware.sha256`：迁移前 2123 个固件文件哈希（旧路径）。
- `manifests/pre-build.sha256`：迁移前 `wifiapp_rel.elf` / `wifiapp_qemu.elf`。
- `manifests/pre-migration-tree.txt`：迁移前树。
- `manifests/migration.ops.tsv` + `migration/rollback.sh`：可逆操作日志与回滚。
- `manifests/pre-{text,ghidra,firmware}-backup.tar.zst`：独立备份。
