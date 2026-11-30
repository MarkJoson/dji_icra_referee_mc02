# MC02 wifiapp 全局重编译工程

目标：把 `FQ1702_MC02_v07.00.00.18_20211122.encx` 中的 `wifiapp` 重建为可编译工程，保持原 ABI/布局，产出可回写的 `.encx`。

## 不可动摇的约束（全部来自 golden/wifiapp.elf）

- MIPS32r2 **大端**、o32、PIC/CPIC（`e_flags=0x70001005`）；
- **Soft float**（`.gnu.attributes`）；
- uClibc + `/lib/ld-uClibc.so.0` + `__uClibc_main`；
- EXEC、基址 `0x400000`、入口 `__start@0x412000`；
- 节布局固定（见 `golden/abi_readelf_-SW.txt`），内部绝对指针只依赖 118 条重定位；
- 导出 1722 个 dynsym（`-rdynamic`）。

## 目录

- `golden/`：原始密文、解密 blob、ELF、ABI 全集、数据节、哈希。**只读**。
- `src/`：重建源码。`src/decomp/` 现在是 25 个模块聚类容器（`cluster_NN_*.c`），
  **不直接编译**；每个原始函数仍按字节存放在容器中。`src/merge_units.tsv` 是唯一
  权威映射，`src/merge_clusters.tsv` 是聚类规则，`src/lab_alias_map.tsv` 是 95 个
  LAB 别名，`symbols.tsv` 为符号表。
- `src/decomp_extra/cluster_extra_units.c`：95 个 alias 文本 + 8 个 standalone stub；
  只有 8 个 stub 编译为 `extra_LAB_*.o`。
- `src/decomp2_ghidra.tar.gz`：原始 Ghidra 参考树（1019 个 `.c` + `index.tsv`）归档。
- `scripts/`：解密/重打包/ABI 检查/符号生成/rootfs 生成；聚类工具
  `unit_source.py`、`extract_units.py`、`merge_decomp.py`、`finalize_merge.sh`、
  `file_count_gate.py`；重命名工具 `apply_renames.py`、`rename_check.py`、
  `rename_batch.sh`、`rename_residual.py`。
- `docs/NAMING.md`、`docs/WAVE2_BRIEF.md`：命名约定与批量重命名工作流；
  `docs/CLUSTERS.md`：容器格式、映射、抽取构建与编辑方法。
- `src/rename_map.tsv`：最终重命名映射；`build/rename_batches/FINAL_STATUS.md`：结果与闸门。
- `sdk/`：OpenWrt 14.07 ar71xx SDK（GCC 4.8.3 Linaro、uClibc 0.9.33.2）。
- `rootfs/`：qemu 验证用最小 rootfs。
- `build/`：编译中间产物；`build/merge_backup/` 保存合并前源码/脚本备份。

## 阶段与闸门

1. 环境：SDK 工具链 hello-world 通过 `abi_check.py` 的 ABI 子集（BE/soft-float/uClibc/符号版本）。
2. 骨架：linker script 还原布局；crt/`__start`/`main` 空实现；输出 ELF 过 ABI 闸门。
3. 代码：按 `src/merge_units.tsv` 从聚类容器抽取 unit 后逐函数编译（原始对象名/flags
   不变）；每批过编译 + ABI 闸门 + `qemu-mips` 冒烟。
4. 运行：qemu 下 `strace` 过初始化、协议、socket；设备节点打桩。
5. 回写：内层包头 → `pack_encx.py` → 实机，保留原包与串口恢复。

## 规则

- 任何阶段不过闸门不进入下一阶段；`golden/` 不修改。
- 新增/修改先跑 `scripts/abi_check.py build/wifiapp.elf`。
- 版本号抬高，`hardware_code=0x01000100`、`security_information=1` 不变。
- 小改用二进制补丁，不必等全量重编译。

## 当前状态

见 `STATUS.md`：环境与布局闸门已通过，全量代码可编译、可链接、qemu 到达 `main`；
2026-12-01 已完成语义重命名与聚类合并（25+1 个容器、维护文件 95 个），
`bash scripts/rename_batch.sh --qemu --require-merged` 全绿。
