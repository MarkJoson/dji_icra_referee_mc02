# rebuild_mc02 分层搬迁方案（环境层 / 应用层 / 工具层）

状态：已执行（2026-12-01）。基线、搬迁、P6 八项闸门与偏差见 `logs/migration/final-gates.md`；全部路径按 §5 映射表落地。UART RX、GPIO 和 OLED 已有实现及回归，本次搬迁以保持现有能力为目标；不以旧的 root panic 作为验收前沿。

## 0. 分层定义与边界规则

三个顶层层，加共享的文档/构建/日志/清单：

- `env/` **环境层**：复现设备状态所需的一切——固件（只读原样）、rootfs、内核/U-Boot 资料、两种 QEMU（`system` 真机级整机模型、`user` 简化 harness）。
- `app/` **应用层**：wifiapp / rm_deamon 的开发与逆向——源码、ABI 参考、构建、升级链/loader 分析、维护包实验。
- `tools/` **工具层**：第三方主机与交叉工具——OpenWrt SDK（含 GCC 与 uClibc）、qemu-host 二进制、Ghidra、binutils/gdb。

边界规则（写进 `docs/LAYERING.md`，评审必查）：

1. `env/` 不依赖 `app/` 的源文件：整机模型只吃固件/镜像，user harness 只吃固件 dump 与 golden 二进制。唯一例外是 `qemu_smoke` 可显式接收 `--elf` 指向 app 构建产物。
2. `app/` 不直接读写 `env/firmware` 的“工作副本”之外的东西：golden 经只读别名 `app/golden` 使用；构建产物只进 `build/app/`。
3. `tools/` 不放项目数据；Ghidra 工程属于工具产物，放 `tools/re/`；版本必须固定并记录来源。
4. 跨层路径只经 `env/env.sh` 的 `MC02_*` 变量，不再用 `dirname $0/..` 猜根目录；不允许绝对 host 路径。
5. 固件、golden、rootfs dump、恢复出的 JFFS2 一律 `chmod -R a-w`，校验和进 `manifests/`。

## 1. 目标结构

```
rebuild_mc02/
├── README.md                     # 分层索引 + 入口
├── MIGRATION_PLAN.md             # 本文件（执行完后移入 docs/）
├── .gitignore                    # build/logs/attic/tools 二进制
├── bin/                          # 稳定入口，不随层移动
│   ├── mc02-env                  # 打印 source 指令或启动子 shell；不能改变父 shell 环境
│   ├── build-app  test-app
│   ├── qemu-user  qemu-system
│   └── sdk-shell
├── env/
│   ├── env.sh                    # MC02_ROOT/ENV/APP/TOOLS/FIRMWARE/BUILD/LOGS
│   ├── sdk -> ../tools/toolchain/sdk
│   ├── firmware/                 # 只读
│   │   ├── README.md             # mtd 分区表、消费者、校验和
│   │   ├── device_flash/         # 原 device_flash 全部
│   │   ├── rootfs_dump/          # 两份 dump
│   │   ├── rootfs_recovered/     # JFFS2 恢复树（原 analysis/rootfs_jffs2）
│   │   └── app_pkg/              # golden 原件+ABI、非 golden 的原始包
│   ├── qemu/
│   │   ├── system/               # 真机级：ar9342 模型、测试内核、stock 测试
│   │   │   ├── README.md FRONTIER.md
│   │   │   ├── src/qemu-8.2.2/   # 当前源码为权威版本；旧 patch 仅供历史参考
│   │   │   ├── assets/           # kernel_spi3.elf 等、flash 符号链接
│   │   │   ├── tools/            # run_ar9342.sh 等
│   │   │   └── initramfs*
│   │   └── user/                 # 简化 harness：qemu_user 全链
│   │       ├── README.md qemu_full.sh qemu_smoke.sh
│   │       ├── stub/             # rm_devstub.c、gen_guest_stub.py
│   │       ├── fixtures/         # fake_wifi、feed_*.py、net_up.py
│   │       ├── min_rootfs/       # 原 rootfs/（smoke 用）
│   │       └── tools/            # make_full_rootfs.sh、make_rootfs.sh(旧)
│   └── analysis/                 # kernel/、uboot/（含 DisasmFull.java）
├── app/
│   ├── README.md STATUS.md
│   ├── golden -> ../env/firmware/app_pkg/golden   # 只读别名
│   ├── src/ include/             # 原 src/ include/
│   ├── scripts/                  # 原 scripts/ 中编译/重命名/ABI 部分
│   ├── docs/                     # NAMING CLUSTERS WAVE2_BRIEF UPGRADE_CHAIN
│   ├── analysis/loader/          # loader 报告与 excerpts
│   ├── reference/decomp2_ghidra.tar.gz
│   └── experiments/              # maintenance/ dump_pkg/ usb-ncm/
├── tools/
│   ├── toolchain/{sdk,sdk.tar.bz2}
│   ├── host/{debs,usr}/          # qemu-system 包、gdb、binutils 解包
│   ├── re/{ghidra_env.sh,ghidra/projects/...}
│   └── selftest/{hello*}
├── build/                        # gitignored
│   ├── app/{objs,maps,*.elf,rename_*,merge_*,unit_src,...}
│   └── env/qemu-user/{rootfs,qemu_out,qemu_sysctl,stub}
├── logs/                         # gitignored
│   ├── qemu-user/ qemu-system/
│   └── legacy/{qemu-system,qemu-user,app-build}/
├── attic/2026-12-01/             # 删除候选暂存，至少保留 7 天
├── docs/{LAYERING,SUMMARY,INVENTORY}.md
└── manifests/{firmware.sha256,golden.sha256,pre-migration-tree.txt,migration.map.tsv}
```

## 2. 基线（搬迁前，必须全部留证）

1. 先创建 `manifests/` 和 `logs/migration/`。查找与本项目相关的 harness/QEMU 进程，核对命令行、工作目录及归属后逐个结束；不得批量结束其他项目的 QEMU 或 Docker。确认本项目无残留写入进程。
2. `find golden device_flash rootfs_dump analysis/rootfs_jffs2 -type f -print0 | sort -z | xargs -0 sha256sum > manifests/firmware.sha256`
3. `find . -path ./analysis/qemu/sys/logs -prune -o -path ./build -prune -o -print > manifests/pre-migration-tree.txt`
4. 复跑三套证据并留在 `logs/migration/pre-*`：
   - `bash scripts/rebuild.sh` 后 `sha256sum build/wifiapp_rel.elf build/wifiapp_qemu.elf > manifests/pre-build.sha256`；`python3 -I scripts/abi_check.py build/wifiapp_rel.elf`；
   - `bash scripts/qemu_full.sh --timeout 45 | tee logs/migration/pre-qemu-user.log`，必须 `RESULT: PASS`；
   - system：运行 `analysis/qemu/sys/measure_userland.sh`、`smoke_shell.sh`、`smoke_gpio.sh`、`smoke_wifiapp.sh`，记录退出码和完整输出；分别验证 JFFS2 用户态、UART RX、GPIO/OLED 及真实 wifiapp 的 OLED 输出。基线失败先排查，不降低验收标准。
5. 先按 §3 审查旧路径和新路径的忽略规则与待跟踪文件；快照文本、脚本和修改过的 QEMU 源码（不含构建产物/日志/固件）。如使用 `git init`，先检查仓库边界及暂存清单再提交。固件不进 git，但必须有独立可恢复副本，清单不能替代备份。
6. 生成映射表后，任何移动都用 `migration/mv.sh old new` 记录，绝不手写回滚。

## 3. `.gitignore`（先于 git init）

```
build/
logs/
attic/
*.core
__pycache__/
tools/toolchain/sdk/
tools/host/usr/
env/qemu/system/src/qemu-8.2.2/build/
env/firmware/device_flash/spi_flash_16MiB.bin
env/firmware/device_flash/*.tar.gz
```
以上只是新布局示例，首次提交前还须覆盖旧路径 `sdk/`、`device_flash/`、`rootfs_dump/`、`analysis/rootfs_jffs2/`、`analysis/qemu/sys/src/qemu-8.2.2/build/`、`analysis/qemu/sys/opt/`、日志及生成文件；逐项审查 Ghidra 工程和第三方 QEMU 源码的体积及来源。明确纳入当前 `hw/mips/ar9342.c` 和构建接入文件，并保存可恢复的源码基线；旧 patch 并不包含当前实现。使用 `git status`、`git check-ignore` 和暂存文件清单核验，不盲目 `git add .`。

## 4. 分阶段执行

### P0 冻结与建骨架（10 min）
- 先创建 §2 留证目录并跑完 §2；再建目标空目录和 `migration/`。
- 实现 `migration/mv.sh`：确认源存在、目标不存在且父目录安全；目标冲突立即失败，不用可能静默跳过的 `mv -n`。移动成功后才追加可可靠编码路径的日志；每步失败即停止。记录重命名、目录创建、软链、权限变化和文件改写，保留原权限及改写前副本。
- 写 `env/env.sh`（只导出变量）与 §1 的 `bin/` 包装器；此时不改任何现有脚本。

### P1 固化只读固件（10 min）
- `migration/mv.sh golden env/firmware/app_pkg/golden`
- `migration/mv.sh device_flash env/firmware/device_flash`
- `migration/mv.sh rootfs_dump env/firmware/rootfs_dump`
- `migration/mv.sh analysis/rootfs_jffs2 env/firmware/rootfs_recovered`
- `ln -s ../env/firmware/app_pkg/golden app/golden`
- `chmod -R a-w env/firmware/*`
- 按映射将基线的旧相对路径转换为新路径后逐文件校验哈希，另核对文件数量、符号链接及权限；不得直接比较含不同路径的原始清单。

### P2 工具层（15 min）
- `migration/mv.sh sdk tools/toolchain`；把解包目录改名 `tools/toolchain/sdk`，tarball 留 `tools/toolchain/sdk.tar.bz2`；`ln -s ../tools/toolchain/sdk env/sdk`。
- `migration/mv.sh analysis/qemu/sys/opt/debs tools/host/debs`（先 `mkdir` 并逐个 mv），`opt/usr` → `tools/host/usr`；`build/hello*`、`hello.c` → `tools/selftest/`。
- `migration/mv.sh ghidra tools/re/ghidra/projects/mc02`；`analysis/ghidra_proj/*` → 同名 `.../projects/<工程>`；`analysis/ghidra_env.sh` → `tools/re/ghidra_env.sh`。
- 把 `ghidra_env.sh` 的绝对 `PROJ` 改为 `PROJ=$(cd "$(dirname "$0")/../.." && pwd)/tools/re/ghidra/projects`。
- 工具链搬迁验证：在 `tools/selftest` 里用新路径编译 hello 过一次 ABI 子集，失败则回滚本阶段。

### P3 拆 QEMU 环境
- system：`analysis/qemu/sys/{src,bin,rom,initramfs,initramfs.cpio,measure_userland.sh,run_ar9342.sh,run_stock_tests.sh,smoke_shell.sh,smoke_gpio.sh,gpio_smoke.S,gpio_smoke.ld,smoke_wifiapp.sh,wrap.lds,README.md}` → `env/qemu/system/` 对应位置（`bin/*.elf` → `assets/kernels/`，`bin/uboot.elf` → `assets/`）。先盘点剩余文件，逐项映射，不直接删除目录壳。
- `spi_flash_16MiB.bin` 改成符号链接：`assets/spi_flash_16MiB.bin -> ../../../firmware/device_flash/20261201-041652/spi_flash_16MiB.bin`；验证链接可读且哈希与原副本一致，原副本进 attic。
- `analysis/qemu/system/README.md` → `env/qemu/system/FRONTIER.md`（与工作区 README 合并去重）。
- user：`scripts/{qemu_full.sh,qemu_smoke.sh,rm_devstub.c,rm_guest_stub.c,gen_guest_stub.py}` → `env/qemu/user/`（`rm_guest_stub.c` 改为生成到 `build/env/qemu-user/stub/`，并改 `gen_guest_stub.py` 输出路径）；`{fake_wifi,feed_frame.py,feed_ir.py,net_up.py,hostmap.c}` → `fixtures/`；`make_full_rootfs.sh,make_rootfs.sh` → `tools/`；`rootfs/` → `min_rootfs/`；`analysis/qemu/user/README.md` → `env/qemu/user/README.md`。
- 日志：`analysis/qemu/sys/logs/*` → `logs/legacy/qemu-system/`；只留 `ar9342_128m.log`、`mc.s`、`build_configure.log` 三份原址副本（压缩）。
- 构建产物：`build/{qemu_rootfs,qemu_out,qemu_sysctl,qemu_manual_rootfs,mip_stub.so,manual_stub.*}` → `build/env/qemu-user/`；`build/qemu_*.log`、`q7_*.log` → `logs/legacy/qemu-user/`。

### P4 归位应用层
- `migration/mv.sh src app/src`、`include app/include`、`docs app/docs`。
- `scripts/` 剩余编译/重命名/合并/ABI 工具全部 → `app/scripts/`；`analysis/loader` → `app/analysis/loader`；`analysis/UPGRADE_CHAIN.md` → `app/docs/UPGRADE_CHAIN.md`；`src/decomp2_ghidra.tar.gz` → `app/reference/`。
- `build/{objs,objs_save,unit_src,map*.txt,wifiapp_*.elf,*.o,reloc_report*,rename_*,merge_*,archive_check_*,dump_pkg,maintenance,usb-ncm-trial,compile_results.tsv}` → `build/app/`；`maintenance`、`dump_pkg`、`usb-ncm-trial` 的交付物/源提升到 `app/experiments/`，其余构建残片进 attic。
- `analysis/{kernel,uboot}` → `env/analysis/`；`analysis/{README,SUMMARY}.md` → `docs/INVENTORY.md`、`docs/SUMMARY.md`；`STATUS.md` → `app/STATUS.md`；`analysis/qemu/system` 与 `analysis/qemu/sys` 目录壳删除。
- `qemu_wifiapp_...core` → attic。

### P5 路径改写（唯一允许改代码的步骤）
- 各入口按实际所在目录定位 `env/env.sh` 并导出变量；由 bin 包装器执行的脚本也须考虑直接调用。子进程中的 `source` 不会改变调用者的 shell，需要用户环境时使用 `source env/env.sh`。
- 重点替换（已清点）：
  - `qemu_full.sh`：`ROOT/build/*` → `$MC02_BUILD_QEMU_USER/*`；`ROOT/scripts/make_full_rootfs.sh` → `$MC02_ENV/qemu/user/tools/...`；`ROOT/scripts/gen_guest_stub.py` 同理；mip_stub 输出改 `$MC02_BUILD_QEMU_USER/stub/`。
  - `make_full_rootfs.sh`：`DUMP=$MC02_FIRMWARE/rootfs_dump/20261130-175320`、`ART_SRC=$MC02_FIRMWARE/rootfs_recovered/art`、`ART_BIN=$MC02_FIRMWARE/device_flash/.../04_mtd4_art.bin`、`OUT=$MC02_BUILD_QEMU_USER/rootfs`；`case $OUT` 校验串同步。
  - `qemu_smoke.sh`：`rootfs/`→`$MC02_ENV/qemu/user/min_rootfs`，`scripts/fake_wifi`→fixtures，`build/*`→`$MC02_BUILD_APP`，ELF 改参数 `--elf`（默认 `$MC02_BUILD_APP/wifiapp_qemu.elf`）。
  - `fix_offsets.py`：删除字面 `ROOT`，从 `MC02_ROOT` 取；SDK 用 `MC02_SDK`。
  - 所有 `SDK=$(ls -d "$ROOT"/sdk/...)` → `SDK=$MC02_SDK`。
  - `run_stock_tests.sh` 注释与 `-cpu`/rom 相对路径；`run_ar9342.sh` 的 kernel/flash/log 路径。
  - 文档与 README 中的旧路径批量更新（`analysis/qemu/sys`→`env/qemu/system` 等）。
- 兼容别名（至少保留 7 天）：根级 `golden device_flash rootfs_dump sdk src include rootfs` 可链接到新位置；`scripts` 已拆分，改用 `bin/` 包装并更新调用。检查并记录每个链接，期限到后单独移除。
- `grep -rIl '/home/robomaster' --exclude-dir=build --exclude-dir=logs .` 必须只剩 `env.sh`/外部署说明中的工具路径。

### P6 验证闸门（全部通过才进入 P7）
1. 按映射校验所有固件文件哈希、数量和链接，检查只读位；不能直接用旧路径执行 `sha256sum -c`。
2. `bash bin/build-app`，将新位置的两 ELF 与基线哈希逐个比较。若不一致，保留差异并定位是否由构建路径或时间戳引入；修复可复现性后再通过，ABI 一致不能代替此闸门。
3. `python3 -I app/scripts/abi_check.py build/app/wifiapp_rel.elf` PASS。
4. `bash env/qemu/user/qemu_smoke.sh` PASS。
5. `bash bin/qemu-user --timeout 45` → `RESULT: PASS`。
6. 重跑 system 的 `measure_userland.sh`、`smoke_shell.sh`、`smoke_gpio.sh`、`smoke_wifiapp.sh`，各自成功并保留日志；确认 JFFS2 用户态、UART RX、GPIO 和 OLED/wifiapp 的基线能力均保留。记录实际耗时，避免固定 10 秒造成误判。
7. 排除历史文档、清单、第三方源码、构建树及兼容链接后，检查活动脚本无失效旧路径及硬编码 host 绝对路径；根目录仅有目标结构及已记录的过渡链接。
8. 在只读挂载上验证 `app/golden` 可读且不可写（`touch` 失败）。

### P7 清理（验收通过并 soak 至少 24 h 后）
- 将 `logs/legacy/` 和候选构建残片列出具体文件、大小、用途及恢复来源；先移入 attic，不直接删除。保留完整基线及必要的前沿日志。
- 将 `build/env/qemu-user/qemu_manual_rootfs/`、残留 core、旧测试内核及早期 `rm_supervisor.c/manual_stub.*` 按清单移入 attic；对无法重建或尚未确认用途的文件继续保留。
- 更新 `README.md` 与 `docs/INVENTORY.md`；过渡链接保留至少 7 天后再移除。
- attic 从最后一次移动起至少保留 7 天。到期后再次核验备份和清单，单独确认精确删除目标；在此之前不宣称可从 Git 和哈希恢复未跟踪内容。

## 5. 映射表（旧 → 新）

| 旧 | 新 | 备注 |
|---|---|---|
| golden/ | env/firmware/app_pkg/golden | `app/golden` 只读别名 |
| device_flash/ | env/firmware/device_flash/ | 含 tar.gz |
| rootfs_dump/ | env/firmware/rootfs_dump/ | |
| analysis/rootfs_jffs2/ | env/firmware/rootfs_recovered/ | |
| sdk/ | tools/toolchain/（目录改名 sdk） | `env/sdk` 别名 |
| ghidra/、analysis/ghidra_proj/、analysis/ghidra_env.sh | tools/re/ghidra/... | 改 PROJ |
| analysis/qemu/sys/opt/ | tools/host/ | |
| analysis/qemu/sys/src/ bin/ rom/ run_* initramfs* | env/qemu/system/ | bin→assets |
| analysis/qemu/sys/logs/ | logs/legacy/qemu-system/ | 裁剪 |
| analysis/qemu/system/README.md | env/qemu/system/FRONTIER.md | |
| analysis/qemu/user/README.md | env/qemu/user/README.md | |
| scripts/qemu_full.sh 等 12 项 | env/qemu/user/ | 见 §P3 |
| rootfs/ | env/qemu/user/min_rootfs/ | |
| scripts/ 编译类 | app/scripts/ | |
| src/ include/ | app/src/ app/include/ | |
| docs/ | app/docs/ | |
| analysis/loader/ UPGRADE_CHAIN.md | app/analysis/loader/、app/docs/ | |
| analysis/kernel/ uboot/ | env/analysis/ | |
| analysis/README.md SUMMARY.md | docs/INVENTORY.md SUMMARY.md | 重写 |
| STATUS.md | app/STATUS.md | |
| build/objs、map*、*.elf、rename/merge/unit_src | build/app/ | |
| build/qemu_*、mip_stub.* | build/env/qemu-user/ | |
| qemu_wifiapp...core | attic/2026-12-01/ | 删除候选 |
| README.md | README.md | 重写为分层索引 |

## 6. 回滚

`migration/rollback.sh` 按成功操作日志逆序恢复，遇到旧路径冲突或缺失立即停止并报告；撤销所建软链与空目录，从备份恢复被改写文件和原权限，再按旧路径逐文件校验基线。先在副本上演练含父子目录拆分、目标冲突及中途失败的回滚。Git 只恢复已跟踪内容；固件及其他未跟踪数据依赖独立备份，哈希清单只能验证不能恢复。

## 7. 风险与对策

| 风险 | 对策 |
|---|---|
| 脚本 `ROOT=dirname/..` 假设断裂 | P5 全量改 env.sh；闸门 7 grep 检查；先跑 smoke 再跑 full |
| `make_full_rootfs` 的 `case $OUT` 白名单 | 同步改串；闸门前置 `set -u` + 打印 OUT |
| OpenWrt SDK 不可重定位（staging_dir 绝对路径） | P2 立即编译 hello 验证；失败则保留 `tools/toolchain` 并在 `STAGING_DIR` 中写死新前缀或重建 SDK |
| Ghidra 工程路径 | 只改 env 脚本的 PROJ；工程用相对打开，不移动 `.rep` 内部文件 |
| 固件被误写 | `chmod a-w` + 清单校验；所有实验复制到 build |
| qemu src 树内 build 带绝对路径 | 搬迁后如需重编，`rm -rf build && 重新 configure`，不要复用 |
| 根属文件（build/logs 中） | `mv` 只改父目录项即可；若需 chmod 用 `chown` 已属用户的部分 |
| 迁移期间并发 harness 写 build | 先 `pgrep` 清零，P0 后不再运行旧路径脚本 |

## 8. 时间线与验收

P0–P5 约 90 min；P6 30 min；soak 24 h；P7 20 min。验收以 §P6 八项全绿为准，任一失败立即 §6 回滚并单开问题，不在半迁移状态继续开发。
