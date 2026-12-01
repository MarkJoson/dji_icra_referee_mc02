# 状态（2026-11-30；2026-12-01 重命名更新；2026-12-01 保真修复）

## 2026-12-01 保真修复（最新）

针对“重建版与原厂行为相差远”的清单，已逐项落地：

1. **`event_publish` 恢复真实实现**：删除 `if (1) return 0;` 与全部 `pub_*` 探针，事件包分配/入队/直投路径按 golden 保留；`event_find/subscribe/unsubscribe` 的链诊断探针一并删除。
2. **4 个原厂跳转包装函数恢复语义**（`src/ghosts.c`）：
   - `protocol_port_zalloc/free` → `heap_malloc/heap_free`（不再用 libc `calloc/free`）；
   - `get_coredump_enable` → `sysparam_get_coredump_enable`；
   - `atcab_nonce_rand` → `atcab_challenge_seed_update`；
   - `wifi_update_state_pre` → `wifi_get_link_info_pre`。
   同时修正 Ghidra 丢参调用：`protocol_port_free(resend)`、`atcab_nonce_rand(p_nonce_words,p_tmp_buf)`。
3. **`WIFI_GetCurConnSsidType`** 删除 `RM_WIFI` 旁路，只返回 `g_wifi_cur_ssid_type`；`protocol_port_transmit` 删除 `robot_id==0x0f && RM_WIFI` 的测试分支。
4. **最终 ELF 去除运行期修补**：删除 decomp 中全部 `dbgv`/`rm_quiet`/内联汇编 RA 探针/`getenv("RM_*")` 开关（含 `RM_STAY`、`RM_NOPAGE`、`RM_FAST`、`RM_WATCH`、`RM_WIFI`），恢复 golden 的 `!=0` 回调判断（删除 `CBK` 文本区间过滤）；`my_exit` 宏删除，`exit` 回到 libc。
   - `src/start.S` 不再安装 sigbus；新增 `src/start_qemu.S` + `scripts/build_qemu.sh`，`sigbus.c` 精简为非对齐访问模拟器，只链接进 `build/app/wifiapp_qemu.elf`。`build/app/wifiapp_rel.elf` 中已无 `dbgv/rm_quiet/sigbus/RM_*` 符号或字符串。
5. **补齐 golden 中未导出的局部回调**：`0x416400`/`0x41646c`（MainPage 上下选择）由 Ghidra `DecompileAt` 补出，作为新 unit 加入 `cluster_05_ui_pages.c` 与 `merge_units.tsv`（decomp 1024、边界 1027；`relocate_blobs.py` 计数同步）。此前这两个数据指针按“函数内偏移”被错误重定位到 `ui_tips_pause` 中段，按键时会跳到 0。
6. **修复 `key_read()` 丢返回值**（Ghidra 反编译缺 `return key_result;`）：此前返回 `$v0` 残留值，GUI 误判按键并执行 `exit(0)`；修复后与 golden 一样可长期驻留。
7. **qemu 冒烟改为真实环境门控**：不再设置 `RM_WIFI/RM_STAY`；`env/qemu/user/fixtures/fake_wifi/bin/iwinfo` 提供已连接 SSID（走 `WIFI_UpdateConnStat` 正常路径），`feed_ir.py` 向 `env/qemu/user/min_rootfs/dev/rm_gpio_ir` 持续写记录避免 `IR_UpdateData` 阻塞。成功判据改为：Wi-Fi 状态建立、3 帧被 `com_rcv` 收到、16 线程/域套接字存在、无 fatal/uncaught、进程存活。注入帧的应答按原厂路由发往 192.168.1.2，不回到注入 socket（golden 同样如此）。
8. **Ghidra 丢返回值/丢参修复（按 golden 反汇编核对）**：
   - 丢返回值：`key_read()`、`atsleep()`、`atidle()`；
   - `protocol_user_unpack` 的 `protocol_extract(node/port)`；
   - `ui_tips_pause` 的 `sleepms(timeout_ms)`；
   - `UiPageDynamicInit`/`armor_loop_handler` 的 `heap_free(page/node)`；
   - `GameState_ClearLightEffectBits(k_light_bit_find_robot)`、`module_state_errno_fault_add(module_idx)`；
   - `com_server_write` 的 `svrsock_send(buf,len)`、`tiny_protocol_handler(pack,len)`；
   - 命中/速度报文 `HOST_ENDIAN_FLOAT()` 的 5 处参数、`PowerSetL2PowerBuffer(power_value)`；
   - `prepare_work_mode(work_mode)` → `RobotState_SetArea(work_mode)`；
   - server-test 0x1414 的 `sysparam_set_robotid/robottype/fun_en` 参数。
9. **ATSHA/ATCA 丢参及栈帧别名修复（按 golden 反汇编逐项核对）**：
   - `atCalcCrc(packet)`：20 个 ATCA 命令构造器（atCheckMAC/atCounter/…/atWrite）恢复传入 `packet`；此前 `a0` 被复用为 CRC 长度临时值，CRC 会写到错误地址。
   - `atcab_challenge(public_key/signature)`：`atcab_verify_extern/stored` 两处按 golden 的 `a0` 传入。
   - `atcab_read_data`/`atcab_write_data` 恢复真实 6 参签名 `(zone,slot,block,offset,buf,size)` 与函数体；`atcab_read_zone/write_zone` 转发 `data/data_size`；两处 `atcab_get_addr(zone,slot,block,offset,&addr)` 恢复 5 参。
   - `sw_sha256_init/update/final` 包装器恢复 `(ctx[,data,len][,digest])` 透传；`AES_init_ctx_iv` 的 `aes_key_expansion(ctx,key)` 恢复。
   - 修正 20 个 ATCA 命令函数的栈帧别名：原 `cmd_packet` 与 `__frame` 宏相差 19~20 字节，且 `data_buf/rsp_packet/rsp_data/...` 未与包缓冲重叠（`atsend` 读到未初始化的 count，数据字段不在包内）。现统一为 `__pkt[]` + `__frame=(__pkt+1)`，字段偏移与 golden 包内偏移（+1/+3/+4/+0x8a…）一致，数据/响应缓冲按 Ghidra 栈偏移重新落位。

**验证**：`bash app/scripts/rebuild.sh` → compile_all 1024/1024、extras 8/8、reloc unmapped 0；`env/qemu/user/qemu_smoke.sh` 连续两次 SMOKE OK；30 s 长跑无 fatal；`abi_check --stage all` 7 PASS/0 FAIL/16 WAIVED。ATSHA 栈帧/丢参修复后再次执行 `rebuild.sh`、`qemu_smoke.sh`（SMOKE OK）与 `abi_check`（7 PASS/0 FAIL/16 WAIVED），并用反汇编核对 `atcab_challenge`/`atcab_write`/`atcab_read_data` 的包内偏移与 golden 一致。

**已知风险（下一步）**：
- 仍有 133 个 `code-offset` 数据指针指向 golden 函数中段（另有 68 个 `code-match` 已按指令序列唯一命中）；除已补的页面回调外，`code-offset` 按“所属函数+偏移”重定位，若对应函数内部布局与 golden 不同仍可能落到错误指令。其中相当一部分是 golden 跳转表（如 `sysparam_set_robotid` 的 `0x446210` 表）指向的 case 标签，重建版用 `-fno-jump-tables` 编译、不再引用这些表；仍需甄别真正被重建代码使用的回调/标签。建议用 golden 反汇编对 `code-offset` 逐项校验，优先处理 `merge_units` 中两个 unit 之间的“缝隙函数”（如 `0x417828/0x417ecc` 同类）。
- `build/merge_baseline/{headers.sha256,source_hashes.tsv}` 与 `rename_check` 的对象哈希是按修复前源码冻结的；本次为有意语义修改，需重新生成基线后才能继续用 `rename_batch.sh --require-merged` 作为回归闸门。
- `trap()` 仍是空函数；golden 为编译器 `break` 指令，仅在除零等不可达路径触发。
- `LAB_0042a4a0..d8` 自动测试跳转桩的空参调用属于尾跳转 ABI 透传（a0/a1 未改），功能上等价，可不动。

## 2026-12-01 全栈分析 / 仿真（最新）

- 设备全片 dump 已作为唯一原料：解压 U-Boot（`env/analysis/uboot/uboot.bin`，基址 0x80010000）与内核（`env/analysis/kernel/vmlinux.bin`，基址 0x80060000），从 JFFS2 恢复 `/art`。
- 三份逆向报告完成：`app/analysis/loader/README.md`（rm_deamon 升级/启动全链，含 golden 二进制 qemu 实测）、`env/analysis/kernel/README.md` + `vmlinux_notes.md`（RM 驱动 ABI/板级/看门狗/模拟器需求）、`env/analysis/uboot/README.md`（boot stub/命令/env/恢复；无网络栈、无密码学）。汇总见 `docs/SUMMARY.md`、`app/docs/UPGRADE_CHAIN.md`。
- 用户态仿真：`env/qemu/user/qemu_full.sh` 在真实 rootfs 上 PASS（20 PASS/0 FAIL/3 WARN）：loader appmd5 闸门、monitor 拉起 wifiapp（16 线程）、UDP 60000/60001、0x80/0x140f 回包、串口、IR、OLED/PPM、ATSHA 校验。架构为私有 PID/mount ns + chroot + DT_NEEDED 注入的 MIPS guest stub + fake iwinfo/net_up；日志 `build/env/qemu-user/qemu_out/`。
- 全系统：QEMU 8.2.2 `hw/mips/ar9342.c` 骨架 + 补丁已编译（`-M ar9342`），真实内核可到控制台/机器表/env 扫描/mtdblock，当前阻塞 SPI 分区与 root panic；见 `env/qemu/system/FRONTIER.md`。

## 重命名（2026-12-01）

- 三阶段重命名已完成并过闸门：286 个函数、1160 个全局宏、2977 个局部/静态、1408 个参数、
  681 个文件内常量；`src/rename_map.tsv` 为最终映射，详见
  `build/app/rename_batches/FINAL_STATUS.md` 和 `docs/NAMING.md`。
- 函数采用布局保持方案：C 标识符语义化，ELF/文件符号仍为旧 Ghidra 名（`__asm__` 别名），
  因此 `.dynstr`/段布局/硬编码地址不变，对象 `.text/.rodata/.data` 哈希与基线完全一致。
- 最终闸门：`bash scripts/rename_batch.sh --qemu` → compile_all 1022/1022、extras 8/8、
  reloc 0 unmapped、ABI 7 PASS/0 FAIL/16 WAIVED、rename_check 18217 passed/0 failed、
  qemu SMOKE OK。

## 聚类合并（2026-12-01）

- 1025 个 `src/decomp/*.c` 合并为 **25 个模块聚类容器**（`cluster_01_boot_main.c` …
  `cluster_25_misc_5.c`），103 个 `src/decomp_extra/*.c` 合并为
  `cluster_extra_units.c`（95 个 alias 文本 + 8 个 standalone stub）。
- `src/decomp2/` 归档为 `src/decomp2_ghidra.tar.gz`（1019 个 `.c` + `index.tsv`）。
- 维护文件总数从约 2234 降到 **95**（计入 `src/`、`include/`、`scripts/`、`docs/`、
  根目录 `*.md`；排除 sdk/build/env/firmware/app_pkg/golden/ghidra/archive/rootfs）。
- 容器只做存储，构建时按 `src/merge_units.tsv`（1128 unit）逐 unit 抽取到
  `build/unit_src/<unit>.c`，用原 basename/flags 编译；对象名、`build/objs/*.o`
  链接顺序、ELF 符号、段布局、硬编码 golden 地址全部不变。
- 清单：`src/merge_units.tsv`（kind/unit/cluster/addr/symbol/object/source/c_name）、
  `src/merge_clusters.tsv`（前缀规则 + misc 地址兜底）、`src/lab_alias_map.tsv`
  （95 alias）、`src/merge_overrides.tsv`；格式与编辑方法见 `docs/CLUSTERS.md`。
- 闸门：`bash scripts/rename_batch.sh --qemu --require-merged` →
  compile_all 1022/1022、extras 8/8 + 95 aliases、reloc unmapped 0（counts 与合并前
  完全一致）、ABI 7 PASS/0 FAIL/16 WAIVED、rename_check 22609 passed/0 failed、
  1030 个对象 section 哈希全部等于基线、1128/1128 源 unit sha256 等于基线、
  qemu SMOKE OK（badpc=0）。
- 头文件冻结（`include/*.h` sha256 闸门）；`gen_globals*.py` 是 rename 前旧生成器，
  默认拒绝运行。合并备份与回滚材料在 `build/merge_backup/20261130T172138Z/`，
  原文件移动到其 `originals_removed/`，未删除。

## 已达成

- 环境/布局/编译闸门全绿（见下“复现”）；`compile_all` 1022/1022、`compile_extras` 8/8
  + 95 个 LAB alias。
- 全量链接 + 数据指针重定位可重复执行：code 16 / code-offset 486 / rodata 969 / bss 1134 / data 12，仅 1 个 reject；`build/reloc_report.tsv`。
- qemu 已越过 main 的 9 项 init 表、全部线程创建、UI 初始化、事件/路由/协议发送路径，并稳定进入 UI/网络并发阶段（16 线程、`/tmp/rm_deamon.client` 建立、UDP 60000/60001 bind）。
- **0x5A 冒烟通过**：`env/qemu/user/qemu_smoke.sh`（配 `env/qemu/user/fixtures/feed_frame.py`）注入查询/载荷帧，`recvfrom=3`、协议 transmitter 回复 `sendto≈300`、`badpc=0`、无 uncaught、域套接字存在；日志 `build/app/qemu_smoke.log`。
- `relocate_blobs.py` 有 `.reloc_stamp`（sha256）幂等闸门；有 reject 时非零退出，当前 unmapped=0。
- `abi_check --stage all`：7 PASS / 0 FAIL / 16 显式 WAIVED（`scripts/abi_waivers.txt` 均带原因：入口/段址由新增函数与自定义 __start 引起；libdl 为 uClibc libpthread 的 dlopen 依赖；UND 差异为我们的 sigbus/ghosts 与省缺 crt）。

## 本轮修掉的系统性错误（均已定位到 golden 反汇编依据）

1. `code` 类型：Ghidra 语义是 `code *` 持有函数地址、`(*p)()` 单次解引用；原 typedef 为函数指针导致二次取指。改为函数类型 `code()`，回调全局宏用 `code **`。
2. `s_` 字符串全局原按取值宏展开，赋给 `char *` 时取到 4 个字符；改成数组左值。
3. 布局：`.rodata/.data` 前必须无其它输入（boot 探针字符串曾顶后 10 字节）；`.bss` 相对 `__gold_bss` 必须是 +0x44 而不是 +0x48（`ALIGN(16)+0xC`）。
4. 重定位误判：路由表 16×0x18 的打包描述符（`mod,?,obj,0xff`）中 module=1 条目落在 BSS 值域，被改写成地址；加入 `scripts/reloc_exclude.txt`（golden VA 区间，脚本内换算）。
5. 486 个“函数中段标签”指针无符号：重定位改为“所属函数+偏移”映射（覆盖函数体、再回退到前一个函数），未映射从 486 降到 1。qemu 的 `_start` gdb 断点问题也由此类指针触发。
6. `heap_malloc/heap_free` 的 Ghidra 反编译失真（初始化被折叠、返回值依赖错）→ 按 golden 反汇编重写（首块/切割/合并、0x80000000 标志）。
7. sigbus 模拟器：分支延迟槽的访存异常时 uc.pc 指向分支；按分支目标+条件恢复。另在 `_exit(90)` 前 dump 栈字。
8. main 的 init 表终止条件用了编译器自建字面量副本地址（0x49892c），而表在 golden rodata（0x469f2c）——改为 `&__gold_rodata+0x40`。
9. `protocol_user_flush_sendlist` 指针算术被二次缩放（地址+字节偏移）；改为按字节走 8×0x68 对象。
10. Ghidra 丢参调用：`event_unsubscribe` 的两处 `heap_free()`、`UiPageRegister` 的两处 `FUN_00415120(local_f0)`（补 push 值）、`com_rcv` 的 fd 表结束地址。另 `FUN_004415d0` 被反编译成 `void`（实为返回节点）。

## 当前阻塞

- **事件订阅链表在并发下被破坏**：`FUN_004415d0` 走到 `next` 为栈值/指令字（如 `0x2b3b316c`、`0x2404003c`、`0x02d00000`），随后 handler 递归栈耗尽。head 本身一直是合法堆指针；插入/删除在 golden 中即无全局锁（`FUN_004415d0` 无锁走路，unsubscribe 只锁订阅者互斥），怀疑：
  1. 我们的堆重写在并发释放/合并下有语义差（需对照 golden 再核 `FUN_0043d9a0` 的合并与哨兵处理）；
  2. 事件节点被释放后仍可从无锁 walk 到达（golden 同款竞态，但 qemu 时序放大）。
  已插桩：`sub_head/sub_walk/sub_next/sub_ins_*/subpush_*/sub_unf/hm_req/hm_ret/hf`。

## 2026-11-30 追加结论（event 链表）

- golden 原 ELF 在本机 qemu/rootfs 下可稳定跑满 20s+（需把 ELF 放短路径并用绝对/相对 rootfs 亦可）；崩溃只在我们重编译体，属语义差而非模拟器时序。
- 读 golden 确认：event 订阅结构 `[0]/[1]` 同时充当“全局订阅链 next”和“每订阅者包队列 head/tail”；`[1]` 仅在首次发布前是事件 id。因此发布后按 id 查找会失配并产生重复订阅，链上会混入包节点（`[0]` 包链、`[1]` 订阅者指针）。golden 靠包链 `[0]` 收敛为 0 而安全。
- 我们的链上出现“栈/未初始化区/指令字”三种伪节点（如 `0x2b3b316c`、`0x02d00000`、`0x8c420000`），说明包节点或池块被当成订阅结构走到了非法 `[1]`。重点核对：`MemPoolInit/MemAddBlksToPool/MemGetBlk/MemPutBlk` 与 `event_publish/event_msg_process` 的字段偏移；以及 `event_unsubscribe` 在释放后是否留下仍可达的节点。
- 已加 `sub_head/sub_node/sub_id/sub_nx/sub_ins_*/subpush_*/sub_unf/hm_*/hf` 全量插桩，用于定位首次伪节点。

## 2026-11-30 追加（qemu 崩溃根因收敛）

- `event_publish` 停用后仍出现伪节点 ⇒ 与包队列无关，源头在“被调用函数保存的 ra 被写成栈/堆/rodata 值”，随后 `jr ra` 跳飞。
- 直接证据（exec 轨迹 + 栈扫描）：`UiPageRegister` 由 `UI_Init` 调用，其 epilogue 的 `jr ra` 目标等于栈地址；`UI_Init` 的栈扫描只剩 `41f104`（就是 `jal UiPageRegister` 的返回点）。
- 已修的相关系统性错误：
  1. **handler gp**：信号若在 libc 内触发，gp 是 libc 的；handler 的所有静态数据（`zero_page`、深度表、打印缓冲）都按 app gp 解析会写坏 libc 的 gp 相对区。handler 入口用内联汇编恢复 `_gp`（必须放在任何静态访问之前）。
  2. handler 关键局部 `pc/insn/addr/op/rs/rt/off/k/base` 全部 `volatile`，并把 P 行缓冲从 40/48 扩到足量（旧 48 实际溢出）。
  3. `UiPageRegister` 的 `UiPageDeInit()` 丢参 → 按 golden 改回 `UiPageDeInit(param_1)`。
  4. **未对齐访问从源头削减**：`undefined2/3/4`、`uint/ushort/ulong/uchar` 等 Ghidra 标量类型全部 `__attribute__((aligned(1)))`，`int/short/long` 指针引用统一改写为 `int_u/short_u/long_u *`；GCC 会生成 `lwl/lwr/swl/swr`（qemu 原生支持）。抖动期 SIGBUS 从每 5k 行上千次降到约百次。注意：GCC 对**直接寻址的局部变量**仍会发 `lw/sw`（即使 odd 偏移），所以信号路径仍需保留。
  5. `protocol_flush_list/port_transmit/定时器/灯效`等剩余裸函数指针调用统一加 `.text` 区间过滤（`CBK`）。
- 已做但不充分的：mprotect 式 `ensure_page`（rd/wr_bytes 对缺页 MAP_FIXED 补零页）以避免 handler 自递归；它只兜底读/写目标，不兜底取指。
- 仍有：偶发被写坏的保存 ra（值为 0/7/栈/rodata/堆），旧位置集中在 `UI_Init→UiPageRegister` 及其上层调用链，`-z now`/单核绑定/CPU 型号均不改变。下一步应在 `UiPageRegister` 返回前逐调用点监视其 ra 槽（已插桩 `up_ra0/up_rachg/ret_rachg`，注意帧尺寸会随插桩变化，偏移取当前反汇编的值），并检查 `UiPageDynamicInit/local_f0` 写越界与 `UiPageDeInit` 回调字段区间。


## 2026-11-30 追加（启动后 GUI 崩溃收敛：重定位/编译器系统性问题）

- 移除 Ghidra 跳表问题：decomp 编译加 `-fno-jump-tables`，避免 .rodata 跳表被重定位脚本误改（链接器生成的表已含正确链接地址）。
- 重定位改为以 `src/decomp` 文件名（即 Ghidra 函数/标签边界）为准的精确映射：`code_map` 精确命中优先；未命中时在目标函数内按 Golden 指令序列匹配；不再使用“所属大函数+偏移”的近似（对 Ghidra 未导出大小/重叠函数会错位）。
- 补齐 decomp2 中缺失的 95 个 Ghidra 源文件；`compile_extras.sh` 对已有完整 decomp 文件的 LAB 只做别名不再重复编译；`relocate_blobs.py` 修复 `re` 导入、加 Golden 指令匹配，unmapped 归零。
- 用 Ghidra headless `DecompileAt` 补出数据指针指向但从未反编译的函数（如 0x417828、0x417ecc 等页面回调），缺失 DAT/UNK 全局按 Golden 地址自动补宏。
- 假栈帧 `__frame` 的尺寸经两轮修正：先按“最大偏移+16”，再按宏的数组元素大小和 `memset/memcpy/read` 字面量长度上调；并在 `__frame` 前加 16B `__pad16`，保证 callee 的入参溢出区落在 caller 帧底部的保留区（此前会覆盖 Ghidra 最低偏移的局部变量/保存槽）。
- 已确认并修复的具体崩溃链：`sysparam_init` 的 `memset(&local_40,0,0x28)` 越出被压小的帧，覆盖自身 saved ra；`gpio_read` 的探测/偏移错位；页面回调字段指向 Ghidra 合并进大函数的 mid-label（跳表式 mid-entry 依赖原帧布局）。
- 探测偏移自动化：`/tmp/fix_offsets.py` 每次改动后按当前反汇编 frame-4 重写所有探针偏移，避免加探针后偏移漂移。

当前状态（RM_QUIET=1, -B 0x10000, LD_PRELOAD=/tmp/ffffmap.so）：初始化、param/sysparam、heap、gpio、页面回调均通过；GUI 线程仍偶发跳 0（最近观测在 UiPageDynamicInit→FUN_004164d8 链返回处），低位页行走由 handler 兜底不致死。下一步继续对 GUI 链剩余帧做 saved-ra 监测，并清理探针后跑 0x5A 注入。


## 2026-11-30 追加（宿主 watchpoint 定位“往 saved ra 写”的指令；ABI 结论）

- 结论：o32 的入参 home 区从“调用发生时的 caller `$sp`”起 16 字节；callee 的 saved ra 在 caller_sp-4。`__pad16` 是否落在帧底由 GCC 自行安排，未使用的 pad 会被消除，不能当布局保证。真正要防的是“数组边界/写入范围”和“函数原型/宽度还原”。
- 已用 **宿主 GDB 硬件 watchpoint + qemu `-d exec` 的 TB 日志** 抓到一次真实写入：写者 TB 的 guest PC 是 `sysparam_get_robottype` 的叶函数 prologue `sw s8,4(sp)`（= caller_sp-4），值是被调用方正常保存 s8。该命中说明越界写也可能来自完全合法的 ABI 写、只是 caller 的帧太小或布局重合；必须看“写地址属于谁”。
- 探针再次按最终机器码校准（`scripts/fix_offsets.py` 现在也重写 `sa + N`）；`wifi_connect_ssid` 现帧 624、槽 620，逐调用检查 `wc_g1/wc_ms/wc_fx/wc_g2..` 全为正常返回地址，`wc_ret` 与期望一致 —— 至少该次 activation 内不再复现清零。
- sigbus 修正：延迟槽在模拟前先求值分支（原先先改寄存器再求值，延迟槽改操作数时错）；安装 `sigaltstack` 并加 `SA_ONSTACK`。LWR `n==4` 掩码在当前代码已正确（`&~0`）。
- 诊断建议固化为流程：命中点停止、看首次非法 PC/首次槽变化，不把 pc=0 后的现象当原始故障；宿主 watch 地址 = guest+0x10000，TB→guest PC 通过 exec 日志的 `[..guest PC..]` 字段回查。


## 2026-11-30 T4/T5 完成（本地闸门均通过）

- T4 产物：`../../firmware_apps/dumper/dump.c`（静态 MIPS，设备服务端）。启动即**同时**监听 60010（AUTH → `TOKEN rmdump-shell` → RMD1）与 60011（同一令牌的命令口），两个监听各自独立线程、常驻不退：dump 期间 shell 照样能连，dump 可重复拉，shell 可多会话。update.sh 只把它侧装为 `/usr/bin/rmdump` 并后台启动，不覆盖 wifiapp/appmd5，不加开机钩子。**默认被动**：完全不碰 wpa/模块，轮询等 wlan0 出现现有 IP 后才开服务；只有设置 `RMD_WIFI_UP` 时才跑原厂 kill/rmmod/insmod/wpa 兜底并配 `.50`。无串口路径。卸载用 `uninstall`（删文件、临时日志与 tmp 载荷，进程活到重启；重刷会先 `killall rmdump` 并 `rm` 旧文件，避免 ETXTBSY 和端口占用）。鉴权读取有 10 s select 超时，SIGPIPE 已忽略：乱连/秒断不会打死或卡死服务。
- 包里层沿用 MC02 的 32B 表 + update.sh/dumper/csv 布局（`u32 magic=0x899a1bcd, version=1, body_len, script_len, file2_len, file3_len, 0, 0`，big-endian；RMTool/更新器先验 magic，缺了会直接报更新失败）；外层 84B IMAGE_HEADER 取原包模板，size/digest/CRC 由 `pack_encx.py` 刷新；`decrypt_encx.py` 复解逐字节一致。产物 `../../firmware_apps/dumper/build/FQ1702_MC02_v07.00.00.18_RMDump.encx`（103,696 B，sha256 `4ac4b83e…ad8c026a`）。update.sh 在 wlan0 无 IP 时会先原地拉起 dump AP（同一套 kill/rmmod/insmod/wpa，默认 `RMDump`/`12345678`，静态 `.50`，并最多等 15 s 能 ping 通 `.2`）再返回，避免 rm_deamon 的 WiFi 状态通道缺失导致升级卡死；`RMD_NO_WIFI_UP=1` 可跳过。后台服务仍用整段子 shell 重定向（`( sleep 2; exec rmdump ) </dev/null >log 2>&1 &`）再加 `sync`，copy/chmod 失败显式 `exit 1`。
- 设备侧不依赖 Python：Python 只在 PC 上。设备命令集来自原厂 update.sh 本身（`/bin/sh`、`cp/chmod/md5sum/awk/xargs/echo`）与固件 WiFi 流程（`killall/ifconfig/rmmod/insmod/wpa_supplicant`）。
- 60011 命令：`sh`、`put`、`get`、`uninstall`、`reboot`、`quit`、`help`；每连接独立线程、无空闲超时（只在 EOF/quit 结束），多会话可同时开；令牌校验 10 s 超时。60010 等不到客户端时每 180 s 记日志继续监听（`RMD_TCP_WAIT` 可调）。两个服务互不阻塞，进程常驻到重启。
- 接收器 `../../firmware_apps/dumper/receive_rootfs.py` 为客户端：`--connect`（默认 192.168.1.50），令牌握手后重建、按清单 MD5 校验；字符/块设备记录 rdev，非 root mknod 拒绝会标 empty-file fallback；selftest 覆盖 fifo。
- T5：`env/qemu/user/tools/make_rootfs.sh` 可重复清空重建；`env/qemu/user/tools/test_rootfs.sh` 重生成后跑 smoke。
- 闸门：`../../firmware_apps/dumper/test_dump_pkg.sh`（构建→复解→update.sh 沙箱→receiver selftest→qemu 设备端 60010 回传 4.1 MB→60011 sh/put/get/uninstall→服务端模式，md5 全过）与 `env/qemu/user/tools/test_rootfs.sh` 均 rc=0，日志 `../../firmware_apps/dumper/build/dump_test.log`、`build/env/qemu-user/rootfs_test.log`。

### 设备上传步骤（待用户执行）

1. 最好保持现有 WiFi 在线再升级（`192.168.1.50` 或 RMTool 当前会话地址），PC 同网段。RMTool 链路是 USB，但 rm_deamon 通过 WiFi UDP 向 `192.168.1.2` 回升级状态，wlan0 down 会停在“升级中”；新 update.sh 检测到无 IP 会先自动拉起 dump AP，所以没连 WiFi 也能完成。
2. WiFi 在线后，USB 接 RMTool，在升级页选择上面的 `.encx`。update.sh 会侧装并后台启动 `/usr/bin/rmdump`；原 app、60000/60001、wpa 不动。若升级过程中 WiFi 短暂掉线，dumper 会一直等它恢复再开服务。
3. PC 用设备的实际地址主动取（下面按 `.50` 写，地址不同就替换）：

```
python3 -I ../../firmware_apps/dumper/receive_rootfs.py --connect 192.168.1.50 --out rootfs_dump
```

（容器版把脚本挂进 `--network host` 的 privileged 容器，`--out /out`。）
4. 接收器校验 md5 并出 tar.gz；`../../firmware_apps/dumper/rmd_shell.py` 随时可连（dump 中也能连）补取文件；用完执行 `uninstall`，文件即删，进程活到重启。
5. 回退：`uninstall`；必要时用原包 `裁判系统固件/FQ1702_MC02_v07.00.00.18_20211122.encx` 整包重刷。闸门全在 qemu 本机回环完成（qemu 用户态 socket 直接落宿主，无需 hostfwd）。

### 设备全片备份（2026-12-01，SSH，只读）

- 全片：`env/firmware/device_flash/20261201-041652/spi_flash_16MiB.bin`（16,777,216 B，sha256 `54758ae8…8c70e6b5`，md5 `4981c439…4dca44d4`）。由 mtd0..mtd4 经 `/dev/mtdNro` 抓取后按序拼接，含 U-Boot 1.1.4-5e61c857-clean、u-boot-env、kernel（OpenWrt r48549 头）、JFFS2 rootfs、ART。
- 同目录保留各分区原文件、`05_mtd5_firmware.bin`、`metadata.txt`（含 `fw_printenv` 全量）、`system.txt`、`MANIFEST.txt`（逐文件 md5/sha256）。
- 一致性：各分区远端 md5 与本地一致；`mtd5 == mtd2+mtd3`（md5 `a1762552…5260ab79`）。
- U-Boot env 关键项：`bootcmd=bootm 0x9F030000`、`fw_addr=0x9F030000`、`uboot_addr=0x9F000000`、TFTP `serverip=192.168.1.2`、按键恢复流程（10 s 上限）。

## 下一步

1. 先核堆：对 `hm_req/hm_ret/hf` 建不变量（无重叠、double free、free 非堆指针告警），对照 golden `43da40/43dc5c/43d9a0` 三段逐指令校对。
2. 事件链表竞态收敛（必要时 watch 具体节点的 next 写入来源）。
3. ~~端口 bind/线程与 0x5A 冒烟~~（已通过）；后续清理探针、补 idempotent 重定位校验。
4. T4/T5 本地闸门已过；待用户在设备执行上传并回传真实 rootfs，再用接收器重建。

## 复现

```
bash app/scripts/rebuild.sh
timeout 12 qemu-mips -L rootfs build/app/wifiapp_rel.elf
bash app/scripts/build_skeleton.sh && python3 -I app/scripts/abi_check.py --stage layout build/app/skeleton.elf
```

## 备注

- qemu 不模拟未对齐访问：`src/sigbus.c` 指令级模拟（仅 qemu）；SIGTRAP 亦用它记录非法取指。
- `scripts/reloc_exclude.txt` 只放“打包字节描述符”区间，新增需给 golden VA 与原因。
- 串口桩由 `make_rootfs.sh` 的 socat 每次生成：`dev/ttyATH0 -> /dev/pts/0`、`ttyGS0 -> /dev/pts/7`（以重生成日志为准）。
