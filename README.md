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
- `src/`：重建源码；`src/decomp/` 为 Ghidra 全量 C 导出；`symbols.tsv` 为符号表。
- `scripts/`：解密/重打包/ABI 检查/符号生成/rootfs 生成；重命名工具 `apply_renames.py`、
  `rename_check.py`、`rename_batch.sh`、`rename_residual.py`。
- `docs/NAMING.md`、`docs/WAVE2_BRIEF.md`：命名约定与批量重命名工作流。
- `src/rename_map.tsv`：最终重命名映射；`build/rename_batches/FINAL_STATUS.md`：结果与闸门。
- `sdk/`：OpenWrt 14.07 ar71xx SDK（GCC 4.8.3 Linaro、uClibc 0.9.33.2）。
- `rootfs/`：qemu 验证用最小 rootfs。
- `build/`：编译中间产物。

## 阶段与闸门

1. 环境：SDK 工具链 hello-world 通过 `abi_check.py` 的 ABI 子集（BE/soft-float/uClibc/符号版本）。
2. 骨架：linker script 还原布局；crt/`__start`/`main` 空实现；输出 ELF 过 ABI 闸门。
3. 代码：按 `src/decomp/index.tsv` 逐函数移植；每批过编译 + ABI 闸门 + `qemu-mips` 冒烟。
4. 运行：qemu 下 `strace` 过初始化、协议、socket；设备节点打桩。
5. 回写：内层包头 → `pack_encx.py` → 实机，保留原包与串口恢复。

## 规则

- 任何阶段不过闸门不进入下一阶段；`golden/` 不修改。
- 新增/修改先跑 `scripts/abi_check.py build/wifiapp.elf`。
- 版本号抬高，`hardware_code=0x01000100`、`security_information=1` 不变。
- 小改用二进制补丁，不必等全量重编译。

## 当前状态

见 `STATUS.md`：环境与布局闸门已通过，全量代码可编译、可链接、qemu 到达 `main`；剩余首要问题是数据段绝对指针迁移与 LAB 地址。
