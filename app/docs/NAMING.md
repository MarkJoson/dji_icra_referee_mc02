# wifiapp decomp naming convention and rename workflow

## Scope

Rename meaningless Ghidra identifiers in the **compiled** tree only. The original
per-function units now live inside `src/decomp/cluster_NN_*.c` and
`src/decomp_extra/cluster_extra_units.c`; edit a unit only through
`scripts/unit_source.py` (or `apply_renames.py`), never by globbing container files.
`src/decomp2_ghidra.tar.gz` is the archived raw Ghidra reference; extract it to
recover original `local_XX` offsets but never edit it in the live tree.

## Convention

- Functions: `<domain>_<verb>_<object>`; callbacks end in `_cb`. Unknown semantics may use
  `pro_cmd_publish_0x<id>` or `<domain>_unknown_<addr>` with low confidence.
- Globals: `g_<domain>_<object>`; pointer globals `p_...`; string/constant tables `k_...`.
- Locals/params: semantic snake_case; pointer locals `p_...`; pointer-to-pointer `pp_...`;
  loop counters may stay `i`/`j`.
- Constants: `k_<domain>_<name>`, file-local `#define`/`enum`, preserving the exact literal
  type/value. Only domain-significant values (protocol ids, module types, error codes, frame
  sizes/offsets, repeated magic values), not every loop bound.
- `s_` prefix only for identifiers that are actually file-static. Do not change storage class.
- No new identifier may equal a macro/global/function/typedef/type name in scope. Check
  `include/ghidra_globals*.h`, `ghidra_protos.h`, `named_values.h`, `ghidra_types.h`.
- `param_1..param_10` are targets; exported `param_read`/`param_write`/`param_init`/
  `param_delete`/`param_dalete_all`/`param_preview_all` are not.
- Never change types, signatures, alignment, declaration order, or code structure.
- Preserve the file-header address comment; add `(was <old-name>)`.

## Do not rename

- Golden exported names in `app/src/symbols.tsv` / `env/firmware/app_pkg/golden/abi_readelf_-Ws.txt`.
- `LAB_*`, `switchD_*`, `caseD_*`, `UNRECOVERED_JUMPTABLE`, `__frame`, `__pad16`,
  `__gold_*`, `_gp`, `__start`, `main`, `sigbus_install`, `dbgv`, `exit`, `register0x*`,
  `_local_*`, `undefined*`, `code`, `ret_t`, `OWN_*`.
- The 6 FUN_ functions without prototypes: `FUN_00417828`, `FUN_00417ecc`, `FUN_00444334`,
  `FUN_0044437c`, `FUN_004443bc`, `FUN_0044440c` (adding a prototype can change implicit-call
  codegen; leave as `DO_NOT_RENAME` unless individually verified).
- The 8 standalone `src/decomp_extra/LAB_0042a4a0..d8.c` stubs (names rewritten by
  `compile_extras.sh --redefine-sym`).

## Function rename mechanism (layout-preserving)

Function renames keep the old Ghidra ELF symbol and unit suffix; only the C identifier changes.
The unit still has a logical source path such as
`src/decomp/0043e284_FUN_0043e284.c` (its block lives in the `pro_cmd` container):

```c
/* 0043e284 FUN_0043e284 */
void pro_cmd_publish_0x0080(undefined4 param_1) __asm__("FUN_0043e284");
void pro_cmd_publish_0x0080(undefined4 param_1) { ... }
```

`include/ghidra_protos.h` keeps the old `OWN_<old>` guard:

```c
#ifndef OWN_FUN_0043e284
int pro_cmd_publish_0x0080() __asm__("FUN_0043e284");
#endif
```

This keeps `.dynstr`/section layout, object names, link order, and all hardcoded golden
addresses unchanged. The build extracts the unit to
`build/unit_src/<unit>.c`, so `-DOWN_<file-suffix>` and the original `try_compile*.sh`
behavior are unchanged. Do **not** rename the unit/symbol. Do **not** add a new-name
`OWN_` guard.

`relocate_blobs.py` now reads the unit/symbol pairs from `src/merge_units.tsv` instead of
source filenames; `rename_check.py` resolves rename-map `file` paths through
`scripts/unit_source.py`.

## Rename map

`src/rename_map.tsv` columns:

```
kind  scope  old_name  new_name  old_addr  file  occurrences  confidence  status  rationale
```

Kinds: `func`, `global`, `local`, `param`, `const`, `static`. `status=DO_NOT_RENAME` entries are
skipped. `scope` is the current C function name for locals/params, or `file` for file-scope
statics. `asm_name` is implicit for `func` (the old name).

Apply with:

```
python3 -I scripts/apply_renames.py --asm-aliases [--dry-run|--validate-only]
```

`--validate-only` is intended for a **not-yet-applied** map. Once the map has been
applied, its `new_name` identifiers are present in the source, so running validation
again on the same map reports self-collisions by design.

For unit-local edits, use `scripts/unit_source.py::replace_unit` (see `docs/CLUSTERS.md`); the
rename map's `file` column is the original logical source path and is resolved to the unit block.
The orchestrator runs the gate wrapper.

## Gates

```
bash scripts/rename_batch.sh                       # clean build + compile/reloc/ABI/rename checks
bash scripts/rename_batch.sh --qemu                # also run qemu smoke
bash scripts/rename_batch.sh --qemu --require-merged  # final merged-tree gate
```

`--require-merged` additionally checks: `src/decomp2` absent, the raw archive present, no
original `<addr>_*.c` files, `file_count_gate.py --max 200`, and frozen `include/*.h`
sha256.

`scripts/rename_check.py` enforces: map applied, asm aliases/prototype guards, global macro RHS
unchanged, unit suffix==defined FUNC, golden defined/UND invariant, `.dynstr`/section layout
unchanged, object `.text`/`.rodata`/`.data` hashes unchanged, no stale `build/objs`, 1128-unit
manifest coverage, 95 alias rows, and cluster-block coverage.

A codegen hash difference is a bug, not an expected layout shift: the layout-preserving mode must
produce byte-identical object sections.

## Current status (2026-12-01)

All three rename waves are applied: 286 function renames, 1160 global macro renames, 2977
local/static, 1408 parameter, and 681 file-local constant entries; see `src/rename_map.tsv` and
`build/app/rename_batches/FINAL_STATUS.md`. The cluster merge is also complete: 25 decomp containers +
1 extras container, 1128 units, `src/decomp2_ghidra.tar.gz`, 95 maintained files. The final gate is
`bash scripts/rename_batch.sh --qemu --require-merged` → 22609 rename checks passed / 0 failed,
all 1030 object section hashes baseline-equal, qemu SMOKE OK.
Shared protocol constant proposals remain in
`build/app/rename_batches/wave1_constants.tsv` for a later opt-in pass.
