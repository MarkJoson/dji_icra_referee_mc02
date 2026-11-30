# Wave 2 brief: file-local locals, parameters, and constants

Read `docs/NAMING.md` first. You own one disjoint file list (`build/rename_work/wave2_A<N>.tsv`).
Wave 1 has frozen function/global names in `src/rename_map.tsv`; use them, do not change them.

## You may edit

- Local variables and parameters in your assigned files: Ghidra temporaries (`uVar/iVar/bVar/
  cVar/sVar/lVar/puVar/piVar/pbVar/pcVar/pvVar/psVar/ppVar/pdVar/tVar`), `Stack_*`,
  `local_*` (including `local_res*`), `in_*`, `extraout_*`, numbered `param_1..param_10`.
- File-local variables/functions that are genuinely `static`; use an `s_` prefix.
- File-local domain constants: add `#define k_...` with the exact literal value/type and replace
  only the intended occurrences.
- Short comments (`/* ... */`) explaining renamed identifiers; preserve the file-header address
  comment and add `(was <old-name>)` where useful.

## You must not

- Edit headers, scripts, `src/decomp2`, other agents' files, or any non-assigned file.
- Rename golden/exported names, `LAB_*`, `switchD_*`, `caseD_*`, `__frame`, `__pad16`,
  `__gold_*`, `_gp`, `register0x*`, `_local_*`, `undefined*`, `code`, `ret_t`, `OWN_*`.
- Rename `param_read`/`param_write`/`param_init`/`param_delete`/`param_dalete_all`/
  `param_preview_all` (golden functions).
- Change types, signatures, storage classes, alignment, declaration order, or control flow.
- Change a `#define local_XX (*( type * )( __frame + OFF ))` other than the macro name; the
  `__frame + OFF` expression must stay byte-identical.
- Add or remove prototypes, include files, or global macros.

## Local macro warning

`local_XX` names are preprocessor macros for one translation unit. Before picking a new name,
scan the whole file for any existing identifier/macro/field with that spelling; a collision
silently changes semantics. Prefer names that are clearly specific to the function
(e.g. `game_state_payload`, `cap_voltage_mv`), not generic words that may already be macros.

## Output

- Edit your assigned files directly.
- Write `build/rename_proposals/wave2_A<N>_edits.tsv` with header:
  `kind	scope	old_name	new_name	file	confidence	rationale`
  `kind` is `local`, `param`, `static`, or `const`; `scope` is the current C function name or
  `file`; `file` is the edited path. This is used for residual/collision validation.
- Compile each edited file with `scripts/try_compile_rel.sh` into a private temp object; fix all
  errors. Do not run `compile_all.sh`, `rebuild.sh`, or `rename_batch.sh` (the orchestrator does).
- Report: files edited, renames count, unresolved/DO_NOT_RENAME identifiers, any suspected
  Wave 1 naming mistake, and any file you could not finish.
