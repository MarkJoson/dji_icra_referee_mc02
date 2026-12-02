#!/usr/bin/env python3
"""Fix the 7 global_group4 pointer macros that were applied with a g_ name.

The group-4 agent finalized these as p_ (pointer convention) after the first
application snapshot was applied. This script renames the applied g_ names to
the final p_ names in source/headers and updates src/rename_map.tsv.
"""
from __future__ import annotations

import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
PAIRS = [
    ("g_oled_line_len_tab_ptr", "p_oled_line_len_tab_ptr"),
    ("g_heap_tail_blk", "p_heap_tail_blk"),
    ("g_heap_free_list", "p_heap_free_list"),
    ("g_heap_first_blk_next", "p_heap_first_blk_next"),
    ("g_heap_tail_next", "p_heap_tail_next"),
    ("g_protocol_send_obj_tab", "p_protocol_send_obj_tab"),
    ("g_protocol_route_tab", "p_protocol_route_tab"),
]


def main() -> int:
    paths = []
    for d in ("src/decomp", "src/decomp_extra", "include"):
        paths += sorted((ROOT / d).glob("*.c")) + sorted((ROOT / d).glob("*.h"))
    repl = dict(PAIRS)
    count = 0
    for p in paths:
        text = p.read_text(encoding="utf-8", errors="replace")
        new = text
        for old, new_name in PAIRS:
            new = re.sub(r"(?<![A-Za-z0-9_])" + re.escape(old) + r"(?![A-Za-z0-9_])", new_name, new)
        if new != text:
            p.write_text(new, encoding="utf-8")
            count += 1
    # Update map new_name where the old DAT_ row currently has the g_ name.
    mp = ROOT / "src" / "rename_map.tsv"
    lines = mp.read_text(encoding="utf-8").splitlines()
    changed = 0
    for i, line in enumerate(lines):
        parts = line.split("\t")
        if len(parts) >= 4 and parts[0] == "global" and parts[3] in repl:
            parts[3] = repl[parts[3]]
            lines[i] = "\t".join(parts)
            changed += 1
    mp.write_text("\n".join(lines) + "\n", encoding="utf-8")
    print(f"files changed={count} map rows changed={changed}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
