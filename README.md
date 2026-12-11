# MC02 分层工作区（rebuild_mc02）

本工作区按 **环境层 / 应用层 / 工具层** 组织，用于复现 DJI RoboMaster MC02
（AR9342，Linux 3.10.49）的固件状态、重建 `wifiapp` 并分析 `rm_deamon` 升级链。
边界规则见 [`docs/LAYERING.md`](docs/LAYERING.md)，完整清单见
[`docs/INVENTORY.md`](docs/INVENTORY.md)，技术总结见
[`docs/SUMMARY.md`](docs/SUMMARY.md)。

```
env/     设备状态：只读固件、rootfs、内核/U-Boot 资料、两套 QEMU
app/     wifiapp CMake 工程、Ghidra 重建归档、rm_deamon 升级链分析
tools/   第三方工具：OpenWrt SDK、qemu-host、Ghidra、binutils/gdb
bin/     稳定入口      build/ 构建产物（gitignored）      logs/ 日志（gitignored）
manifests/ 哈希、迁移映射与迁移前快照      migration/ 迁移脚本
docs/    工作区文档
```

## 快速入口

```bash
bin/mc02-env                 # 打印 source 指令
eval "$(bin/mc02-env)"       # 把 MC02_* 变量载入当前 shell
bin/build-app                # 构建 Host 和 MIPS，也可指定 --host 或 --mips
bin/test-app                 # 23 项 Host 单元测试 + QEMU MIPS smoke
bin/qemu-user --timeout 45   # 真实 rootfs + loader + wifiapp 全链路
bin/qemu-system --timeout 45 # ar9342 整机模型
bin/sdk-shell                # 带交叉工具链的 shell
```

单独运行（不经过 bin/）时，先 `source env/env.sh`；所有跨层路径都经
`MC02_ROOT / MC02_ENV / MC02_APP / MC02_TOOLS / MC02_FIRMWARE / MC02_BUILD /
MC02_LOGS` 取得，不再由 `dirname $0/..` 猜根目录。

构建产物为 `build/app/host/wifiapp_v2` 和 `build/app/mips/wifiapp_v2`。
USB API 模式、OLED 操作和 NUC 接入见 [MC02 USB 裁判 API](README_API.md)。

## 关键位置

| 内容 | 路径 |
|---|---|
| 只读设备固件（mtd0–mtd5、golden） | `env/firmware/` |
| QEMU user harness（真实 loader/wifiapp） | `env/qemu/user/` |
| QEMU ar9342 整机模型 | `env/qemu/system/` |
| 内核/U-Boot 逆向资料 | `env/analysis/` |
| wifiapp CMake 工程 | `app/CMakeLists.txt`、`app/{cmake,include,src,tests}/` |
| Ghidra 重建参考快照 | `app/legacy/` |
| golden 只读别名 | `app/golden` |
| OpenWrt SDK（GCC 4.8/uClibc） | `tools/toolchain/sdk` |
| Ghidra 工程与环境脚本 | `tools/re/` |

## 基线留证

- `manifests/firmware.sha256`：迁移前 2123 个固件文件哈希（旧路径，需按
  `manifests/migration.ops.tsv` 映射后校验）。
- `manifests/pre-build.sha256`：迁移前两枚 ELF 的哈希。
- `manifests/migration.ops.tsv`：所有搬迁/建目录/软链/改权限/改文件操作，供
  `migration/rollback.sh` 逆序回滚。
- `manifests/pre-*.tar.zst`：迁移前文本、Ghidra 工程与固件的独立备份
  （`*.sha256` 只验证，不替代备份）。
- `logs/migration/pre-*`：迁移前 build / qemu-user / system 四套证据。
- `logs/legacy/qemu-system/originals/`：旧 QEMU 整机日志的 gzip 基线。
