# wifiapp decomp cluster containers

## Why containers instead of merged translation units

The rebuild has two hard constraints that a normal multi-function merge would break:

1. function-level machine code must stay byte-identical (current objects are one unit
   per TU at `-O0`);
2. hardcoded golden addresses (`0x48afac`, `0x489894`, RobotCfgTab addresses,
   `src/start.S` composed addresses, ...) depend on the exact `.text/.rodata/.data/.bss`
   layout and on the existing object link order.

Compiling several original units as one TU would change file-scope static/macro
namespaces (49 conflicting macros, 40 cross-file macro leaks, no `#undef`), require
~1019 `OWN_*` prototype suppressions, shift `.rodata` relocation addends and
function/data ordering. Therefore:

- `src/decomp/cluster_NN_*.c` and `src/decomp_extra/cluster_extra_units.c` are
  **storage containers**, never compiled as translation units;
- the build extracts each original unit to `build/unit_src/<unit>.c` (same basename)
  and compiles it with the unchanged `try_compile*.sh`, producing the same object;
- object names, `build/objs/*.o` link order, ELF symbols, section layout and
  hardcoded addresses stay unchanged.

## Layout

`src/decomp/` has 25 containers named by the dominant module prefix:

```
cluster_01_boot_main        cluster_02_pro_cmd          cluster_03_protocol_core
cluster_04_event_fifo       cluster_05_ui_pages         cluster_06_ui_render
cluster_07_comm             cluster_08_sysparam         cluster_09_game_state
cluster_10_power_shooter    cluster_11_armor_ir         cluster_12_atcab
cluster_13_atcah_atsha      cluster_14_crypto_algo      cluster_15_autotest
cluster_16_heap_mem         cluster_17_err_log          cluster_18_gpio_key
cluster_19_time             cluster_20_misc_0           cluster_21_misc_1
cluster_22_misc_2           cluster_23_misc_3           cluster_24_misc_4
cluster_25_misc_5
```

`src/decomp_extra/cluster_extra_units.c` stores the 95 alias-only extra texts and
the 8 standalone `LAB_0042a4a0..d8` stubs. Only the 8 stubs are compiled
(`extra_LAB_*.o`); the 95 alias texts are kept for provenance/tooling and produce
objcopy aliases only.

The 3 special `src/decomp` units (`_init`, `__start`, `_fini`) are stored in
`cluster_01_boot_main.c`, marked `special`, and are not compiled (they come from
`src/start.S`).

## Container format

Each original file is stored byte-exactly:

```c
/* Cluster: pro_cmd
 * STORAGE CONTAINER ONLY - never compiled as a translation unit.
 * Build extracts each UNIT block to build/unit_src/<unit>.c.
 * See src/merge_units.tsv and docs/CLUSTERS.md.
 */
/* ===== UNIT BEGIN 0043e284_FUN_0043e284 BYTES=1234 SHA256=<64hex> ===== */
<exactly 1234 original bytes>
/* ===== UNIT END 0043e284_FUN_0043e284 ===== */
```

- `BYTES` is authoritative; the parser reads exactly that many bytes, requires the
  separator newline and the exact END line, and verifies SHA-256.
- Extraction writes only the body (never the separator), so no-trailing-newline and
  multiple-trailing-newline files are preserved.
- `scripts/unit_source.py` is the only reader/writer. Do not glob container files.

## Manifests

### `src/merge_units.tsv` (1128 rows, authoritative)

```
kind  unit  cluster  order  addr  symbol  object_stem  source  c_name
```

- `kind`: `decomp` (1022, compiled), `special` (3, stored only), `extra` (8, compiled
  as `extra_LAB_<addr>.o`), `extra_alias` (95, objcopy alias only).
- `symbol`: original filename suffix / old ELF symbol for decomp/special;
  `FUN_<addr>` for extra; empty for alias.
- `object_stem`: decomp unit itself; `extra_LAB_<addr>` for extra; empty for
  special/alias.
- `source`: original logical path (`src/decomp/...` or `src/decomp_extra/...`); used
  by tooling and by `finalize_merge.sh`'s move whitelist.
- `c_name`: semantic C name used by cluster rules (from `src/rename_map.tsv` for
  renamed functions, otherwise the filename suffix).

### `src/lab_alias_map.tsv` (95 rows)

```
lab_addr  target_object_stem  target_symbol
```

`compile_extras.sh` verifies the target object has exactly one `.text` FUNC at offset
0 (today 95/95) and adds `LAB_<addr>=.text:0`.

### `src/merge_clusters.tsv` / `src/merge_overrides.tsv`

Ordered global prefix rules plus six address fallback bins (`misc_0..5`). Prefix
rows are matched in order on `c_name`; `misc_*` rows have an empty pattern and an
address range. `merge_overrides.tsv` (`unit  cluster  reason`) is applied first and
is initially empty. These files are used only for initial generation/regeneration;
`merge_units.tsv` is the runtime authority.

## Build flow

1. `compile_all.sh` runs `extract_units.py --kind decomp`, clearing
   `build/unit_src`, then loops `kind=decomp` rows in `merge_units.tsv`, compiling
   `build/unit_src/<unit>.c` to `build/objs/<unit>.o` with the original
   `try_compile*.sh` (basename unchanged, so `-DOWN_<own>` is unchanged).
2. `compile_extras.sh` runs `extract_units.py --kind extra --no-clean`, adds the 95
   aliases from `lab_alias_map.tsv`, and compiles the 8 stubs exactly as before.
3. `build_all_rel.sh` links `build/objs/*.o` in the same order (object stems
   unchanged); `relocate_blobs.py` reads `merge_units.tsv` (including the 3 specials)
   for `dstart/dmap`.
4. `rename_check.py` resolves rename-map `file` paths through `unit_source.py` and
   keeps the per-object section hash gate.

## Editing a unit

Use the helper instead of hand-editing BYTES/SHA:

```bash
python3 - <<'PY'
import sys
sys.path.insert(0, "scripts")
import unit_source as us
idx = us.SourceIndex()
text = idx.text_for("src/decomp/0043e284_FUN_0043e284.c")
# modify text ...
idx.replace_unit("0043e284_FUN_0043e284", text.encode())
PY
python3 -I scripts/merge_decomp.py --check
```

`replace_unit` recomputes `BYTES` and `SHA256` and rewrites the containing cluster
atomically. After edits run:

```bash
bash scripts/rename_batch.sh --qemu --require-merged
```

## Legacy tooling

- `gen_globals.py` / `gen_globals_rel.py` predate the semantic rename. The checked-in
  headers were maintained by `apply_renames.py::rename_global_headers()` and have
  2026 `#define`s, while the old generators can reproduce only ~862. They refuse to
  run by default; `--legacy` is for archaeology only. Headers are frozen and checked
  by `build/merge_baseline/headers.sha256`.
- `fix_offsets.py`, `fix_locals.py`, `fix_global4_p_aliases.py` are one-off
  pre-cluster helpers; their hardcoded paths no longer apply. They are not part of
  any gate.
- `rename_residual.py` and `apply_renames.py` use `unit_source.py` and keep working
  against the containers.

## Rollback

Backups live in `build/merge_backup/<stamp>/`:

- `src-decomp.tar.gz`, `src-decomp-extra.tar.gz`, `include.tar.gz`, `scripts.tar.gz`,
  `src-maps.tar.gz`, `rename_baseline.tar.gz`;
- `decomp2_removed/decomp2/` (raw Ghidra tree after archiving);
- `originals_removed/src/...` (the 1128 original per-function files).

`src/decomp2_ghidra.tar.gz` is the live raw reference archive (1019 `.c` +
`index.tsv`). See `STATUS.md` for the final gate numbers.
