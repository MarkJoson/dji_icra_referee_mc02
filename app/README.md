# app — 应用层

`wifiapp` 的主 CMake 工程与 `rm_deamon` 升级链分析。通过 `app/golden`
访问只读 golden，构建产物写入 `build/app/`。

## 目录

- `CMakeLists.txt`、`cmake/`：主工程配置、编译告警配置与 MIPS 交叉工具链。
- `src/`、`include/`：当前实现与头文件。
- `tests/`：Host 单元测试及测试数据。
- `legacy/{src,include,scripts}/`：Ghidra 重建参考快照，保留聚类容器、映射表、
  构建头及重建和 ABI 工具，用于等价性比较。
- `docs/`：命名约定（`NAMING.md`）、批量重命名工作流（`WAVE2_BRIEF.md`）、
  容器格式（`CLUSTERS.md`）、升级链（`UPGRADE_CHAIN.md`）。
- `analysis/loader/`：`rm_deamon` 报告、反汇编摘录与实测 harness。
- `reference/decomp2_ghidra.tar.gz`：原始 Ghidra 参考树归档。
- `experiments/`：维护包、dump 包、USB-NCM 实验。
- `STATUS.md`：Ghidra 重建状态与闸门记录。

## 构建与测试

```bash
bin/build-app        # 默认 --all，也可指定 --host 或 --mips
bin/test-app         # Host 单元测试和 QEMU MIPS smoke
MC02_SKIP_SMOKE=1 bin/test-app
bash env/qemu/user/qemu_smoke.sh --elf build/app/mips/wifiapp_v2
```

Host 构建启用 Mock HAL、ASan/UBSan 和 23 项单元测试，输出
`build/app/host/wifiapp_v2`。MIPS 构建使用 OpenWrt SDK 和 Linux HAL，输出
`build/app/mips/wifiapp_v2`，供 QEMU user smoke 使用。

## Ghidra 重建归档的 ABI 基线

- MIPS32r2 大端、o32、PIC/CPIC（`e_flags=0x70001005`）、soft float；
- uClibc + `/lib/ld-uClibc.so.0` + `__uClibc_main`；
- EXEC、基址 `0x400000`、入口 `__start@0x412000`；
- 节布局固定（`env/firmware/app_pkg/golden/abi_readelf_-SW.txt`），内部绝对指针
  只依赖 118 条重定位；
- 导出 1722 个 dynsym（`-rdynamic`）。

归档重建使用这些 ABI 闸门，并记录了版本号抬高以及
`hardware_code=0x01000100`、`security_information=1` 两个固定值。
