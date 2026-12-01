# env/firmware — 只读设备固件

本目录整体 `chmod -R a-w`，用于复现设备状态，禁止原地修改。需要实验时复制到
`build/`。完整性以 `manifests/firmware.sha256`（迁移前旧路径）为准，按
`manifests/migration.ops.tsv` 映射后校验。

## 目录

| 路径 | 内容 |
|---|---|
| `device_flash/20261201-041652/` | 16 MiB SPI 全片与 mtd0–mtd5 分区、`MANIFEST.txt`、`metadata.txt` |
| `device_flash/20261201-041652.tar.gz` | 同上的固定归档 |
| `rootfs_dump/20261130-175320/` | 设备运行时 `/` 快照（qemu-user 组装原料） |
| `rootfs_dump/20261130-175320.tar.gz` | 快照归档 |
| `rootfs_dump/20261201-141834/` | 第二次 `/` 快照 |
| `rootfs_dump/20261201-141834.tgz` | 第二次快照归档 |
| `rootfs_recovered/` | mtd3 JFFS2 恢复树（含 `/art`） |
| `app_pkg/golden/` | golden `wifiapp.elf`、ABI readelf 全集、数据节、`update.sh`、原始 `.bin` |

## mtd 布局（`MC02_FLASH=…/spi_flash_16MiB.bin`）

| 分区 | 偏移 | 大小 | 内容 | 消费者 |
|---|---|---|---|---|
| mtd0 | 0x000000 | 128 KiB | U-Boot 1.1.4（XIP stub + LZMA 主体） | `env/analysis/uboot`、`env/qemu/system` |
| mtd1 | 0x020000 | 64 KiB | U-Boot env（`bootcmd=bootm 0x9F030000` 等） | 同上 |
| mtd2 | 0x030000 | 1088 KiB | 内核（OpenWrt r48549 头 + LZMA） | `env/qemu/system`、`env/analysis/kernel` |
| mtd3 | 0x140000 | 15040 KiB | JFFS2 rootfs（实际运行根） | `env/qemu/user`、`rootfs_recovered` |
| mtd4 | 0x00500000 | 64 KiB | ART 校准 | `make_full_rootfs.sh` → `/dev/caldata` |
| mtd5 | 0x0510000 | 16128 KiB | firmware = mtd2+mtd3 | 升级链分析 |

`05_mtd5_firmware.bin` 的 md5 为 `a17625526cb7379007303b6e5260ab79`，等于
mtd2+mtd3；全片 `spi_flash_16MiB.bin` 的 sha256 为
`54758ae80ff3a8ac538b1b6170dec87312704ade226bded72f825c108c70e6b5`
（`env/qemu/system/assets/spi_flash_16MiB.bin` 是指向本目录的软链）。

## 注意

- 3 个 `etc/robomaster/config/armor_cpuid`（两份 dump + 恢复树）来源权限为
  `--w---xr--`，为可校验加了 owner 读，现为 `r---xr--r--`；变更记录在
  `manifests/migration.ops.tsv`。
- 固件的独立可恢复备份：`manifests/pre-firmware-backup.tar.zst`（74M）。
- 任何“工作副本”放 `build/env/qemu-user/` 或 `build/app/`，不要写回本目录。
