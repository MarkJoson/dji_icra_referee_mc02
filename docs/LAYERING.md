# 分层边界规则

三个顶层层加共享的文档/构建/日志/清单。评审以本文件为准。

## 层的职责

- `env/` **环境层**：复现设备状态所需的一切——固件（只读原样）、rootfs、
  内核/U-Boot 资料、两种 QEMU（`system` 真机级整机模型、`user` 简化 harness）。
- `app/` **应用层**：wifiapp / rm_deamon 的开发与逆向——源码、ABI 参考、构建、
  升级链/loader 分析、维护包实验。
- `tools/` **工具层**：第三方主机与交叉工具——OpenWrt SDK（含 GCC 与 uClibc）、
  qemu-host 二进制、Ghidra、binutils/gdb。

## 规则（评审必查）

1. `env/` 不依赖 `app/` 的源文件：整机模型只吃固件/镜像，user harness 只吃固件
   dump 与 golden 二进制。唯一例外是 `qemu_smoke` 可显式接收 `--elf` 指向 app
   构建产物（默认 `$MC02_BUILD_APP/wifiapp_qemu.elf`）。
2. `app/` 不直接读写 `env/firmware` 的“工作副本”之外的东西：golden 经只读别名
   `app/golden` 使用；构建产物只进 `build/app/`。
3. `tools/` 不放项目数据；Ghidra 工程属于工具产物，放 `tools/re/`；版本必须固定
   并记录来源。
4. 跨层路径只经 `env/env.sh` 的 `MC02_*` 变量，不再用 `dirname $0/..` 猜根目录；
   不允许绝对 host 路径。
5. 固件、golden、rootfs dump、恢复出的 JFFS2 一律 `chmod -R a-w`，校验和进
   `manifests/`。

## 变量

`env/env.sh` 只导出变量，不改变调用者环境：

| 变量 | 含义 |
|---|---|
| `MC02_ROOT` | 工作区根 |
| `MC02_ENV` / `MC02_APP` / `MC02_TOOLS` | 三个顶层层 |
| `MC02_FIRMWARE` | `env/firmware`（只读） |
| `MC02_SDK` | `tools/toolchain/sdk` |
| `MC02_BUILD` / `MC02_BUILD_APP` / `MC02_BUILD_QEMU_USER` | 构建产物 |
| `MC02_LOGS` / `MC02_MANIFESTS` / `MC02_ATTIC` | 日志、清单、删除候选 |

入口脚本按自身实际位置定位 `env/env.sh` 后 source；`bin/` 包装器在子进程里
source，不会改变调用者 shell，需要当前 shell 环境时用
`eval "$(bin/mc02-env)"`。

## 构建产物与日志

- 应用构建只写 `build/app/`（对象、map、`wifiapp_*.elf`、reloc 报告、rename/
  merge 备份）。
- QEMU user harness 只写 `build/env/qemu-user/`（rootfs、qemu_out、sysctl、
  生成的 stub 与 host 侧辅助程序）。
- 日志归 `logs/qemu-user/`、`logs/qemu-system/`；历史日志在 `logs/legacy/`。
- `attic/2026-12-01/` 只存放删除候选，至少保留 7 天；升级前先列清单再移入。

## 只读与校验

`env/firmware` 已 `chmod -R a-w`；3 个从 JFFS2 恢复的 `armor_cpuid` 另加
`u+r` 以便校验，权限变更记录在 `manifests/migration.ops.tsv`。固件的迁移前
哈希保存在 `manifests/firmware.sha256`（旧路径），映射后校验命令示例：

```bash
sed -e 's#  golden/#  env/firmware/app_pkg/golden/#' \
    -e 's#  device_flash/#  env/firmware/device_flash/#' \
    -e 's#  rootfs_dump/#  env/firmware/rootfs_dump/#' \
    -e 's#  analysis/rootfs_jffs2/#  env/firmware/rootfs_recovered/#' \
    manifests/firmware.sha256 > /tmp/firmware-mapped.sha256
sha256sum -c /tmp/firmware-mapped.sha256
```
