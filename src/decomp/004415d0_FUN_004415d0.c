/* 004415d0 FUN_004415d0 */

extern void dbgv(const char*,unsigned); extern int rm_quiet;
int FUN_004415d0(int param_1)

{
  int_u *piVar1;

  piVar1 = (int_u *)DAT_01893738;
  while (piVar1 != (int_u *)0x0) {
    int nx;
    if ((unsigned)piVar1 - 0x4a2000u >= 0x18b0000u - 0x4a2000u) {
      if (!rm_quiet) dbgv("badnode",(unsigned)piVar1);
      if (!rm_quiet) dbgv("b0",(unsigned)*piVar1); if (!rm_quiet) dbgv("b1",(unsigned)piVar1[1]);
    }
    if (piVar1[1] == param_1) break;
    nx = *piVar1;
    piVar1 = (int_u *)nx;
  }
  return (int)piVar1;
}
