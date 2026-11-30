# wifiapp decomp naming convention and rename workflow

## Scope

Rename meaningless Ghidra identifiers in the **compiled** tree only:
`src/decomp/*.c` and `src/decomp_extra/*.c`. `src/decomp2` is a read-only raw Ghidra
reference; use it to recover original `local_XX` offsets but never edit it.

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

- Golden exported names in `src/symbols.tsv` / `golden/abi_readelf_-Ws.txt`.
- `LAB_*`, `switchD_*`, `caseD_*`, `UNRECOVERED_JUMPTABLE`, `__frame`, `__pad16`,
  `__gold_*`, `_gp`, `__start`, `main`, `sigbus_install`, `dbgv`, `exit`, `register0x*`,
  `_local_*`, `undefined*`, `code`, `ret_t`, `OWN_*`.
- The 6 FUN_ functions without prototypes: `FUN_00417828`, `FUN_00417ecc`, `FUN_00444334`,
  `FUN_0044437c`, `FUN_004443bc`, `FUN_0044440c` (adding a prototype can change implicit-call
  codegen; leave as `DO_NOT_RENAME` unless individually verified).
- The 8 standalone `src/decomp_extra/LAB_0042a4a0..d8.c` stubs (names rewritten by
  `compile_extras.sh --redefine-sym`).

## Function rename mechanism (layout-preserving)

Function renames keep the old Ghidra ELF symbol and file suffix; only the C identifier changes:

```c
/* src/decomp/0043e284_FUN_0043e284.c */
void pro_cmd_publish_0x0080(undefined4 param_1) __asm__("FUN_0043e284");
void pro_cmd_publish_0x0080(undefined4 param_1) { ... }
```

`include/ghidra_protos.h` keeps the old `OWN_<old>` guard:

```c
#ifndef OWN_FUN_0043e284
int pro_cmd_publish_0x0080() __asm__("FUN_0043e284");
#endif
```

This keeps `relocate_blobs.py`'s `filename==symbol` invariant, `.dynstr`/section layout, and all
hardcoded golden addresses unchanged. Do **not** rename the file. Do **not** add a new-name
`OWN_` guard; `-DOWN_<file-suffix>` must suppress the prototype in the defining TU.

Batch 0 (the 70 one-line command publishers and their `g_pro_cmd_publisher_*` macros) is already
applied in this mode.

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

For Wave 2 file-local edits, agents edit their own files directly; the orchestrator runs the
gate wrapper.

## Gates

```
bash scripts/rename_batch.sh            # clean build + compile/reloc/ABI/rename checks
bash scripts/rename_batch.sh --qemu     # also run qemu smoke
```

`scripts/rename_check.py` enforces: map applied, asm aliases/prototype guards, global macro RHS
unchanged, file suffix==defined FUNC, golden defined/UND invariant, `.dynstr`/section layout
unchanged, object `.text`/`.rodata`/`.data` hashes unchanged, and no stale `build/objs`.

A codegen hash difference is a bug, not an expected layout shift: the layout-preserving mode must
produce byte-identical object sections.

## Current status (2026-12-01)

All three waves are applied: 286 function renames, 1160 global macro renames, 2977 local/static,
1408 parameter, and 681 file-local constant entries; see `src/rename_map.tsv` and
`build/rename_batches/FINAL_STATUS.md`. The final gate is `bash scripts/rename_batch.sh --qemu`
(1022/1022 compile, 0 reloc rejects, ABI 7/0/16, 18217 rename checks, SMOKE OK). Shared protocol
constant proposals remain in `build/rename_batches/wave1_constants.tsv` for a later opt-in pass.
