extern void dbgv(const char*,unsigned); extern int rm_quiet;
/* 004446e0 add_test_table_info */

bool add_test_table_info(undefined4 param_1)

{
  bool bVar1;
  undefined4 *puVar2;
  
  if (!rm_quiet) dbgv("ati_p1",(unsigned)(uintptr_t)param_1);
  bVar1 = DAT_01897910 < 0x1e;
  if (bVar1) {
    puVar2 = &DAT_01897914 + DAT_01897910;
    DAT_01897910 = DAT_01897910 + 1;
    *puVar2 = param_1; if (!rm_quiet) dbgv("ati_idx",DAT_01897910); if (!rm_quiet) dbgv("ati_slot",(unsigned)(uintptr_t)puVar2);
  }
  return bVar1;
}


