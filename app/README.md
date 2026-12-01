# app — 应用层

`wifiapp` 的重建工程与 `rm_deamon` 升级链分析。只读 golden 经 `app/golden`
访问；构建产物只进 `build/app/`。

## 目录

- `src/`：25 个模块聚类容器（`decomp/cluster_NN_*.c`，不直接编译）+ 1 个 extras
  容器；`merge_units.tsv` 是唯一权威映射，`merge_clusters.tsv` 是聚类规则，
  `lab_alias_map.tsv` 是 95 个 LAB 别名，`symbols.tsv` 为符号表。
- `include/`：Ghidra 类型/全局对象/原型/命名值等构建头。
- `scripts/`：抽取、编译、链接、重定位、合并、重命名与 ABI 工具。
- `docs/`：命名约定（`NAMING.md`）、批量重命名工作流（`WAVE2_BRIEF.md`）、
  容器格式（`CLUSTERS.md`）、升级链（`UPGRADE_CHAIN.md`）。
- `analysis/loader/`：`rm_deamon` 报告、反汇编摘录与实测 harness。
- `reference/decomp2_ghidra.tar.gz`：原始 Ghidra 参考树归档。
- `experiments/`：维护包、dump 包、USB-NCM 实验。
- `STATUS.md`：当前状态与闸门结果。

## 构建与测试

```bash
bin/build-app      # 等价于 bash app/scripts/rebuild.sh
bin/test-app       # abi_check + qemu user smoke
python3 -I app/scripts/abi_check.py build/app/wifiapp_rel.elf
bash env/qemu/user/qemu_smoke.sh --elf build/app/wifiapp_qemu.elf
```

`rebuild.sh` 依次执行 `compile_all.sh`（1024 个 unit）、`compile_extras.sh`
（8 个 standalone + 95 个别名）、`build_all_rel.sh`、`relocate_blobs.py`、
`build_qemu.sh`；输出到 `$MC02_BUILD_APP/`。

## 不可动摇的 ABI（来自 golden）

- MIPS32r2 大端、o32、PIC/CPIC（`e_flags=0x70001005`）、soft float；
- uClibc + `/lib/ld-uClibc.so.0` + `__uClibc_main`；
- EXEC、基址 `0x400000`、入口 `__start@0x412000`；
- 节布局固定（`env/firmware/app_pkg/golden/abi_readelf_-SW.txt`），内部绝对指针
  只依赖 118 条重定位；
- 导出 1722 个 dynsym（`-rdynamic`）。

任何阶段不过闸门不进入下一阶段；golden 不修改。版本号抬高，
`hardware_code=0x01000100`、`security_information=1` 不变。
