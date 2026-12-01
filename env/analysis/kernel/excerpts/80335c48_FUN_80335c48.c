/* 80335c48 FUN_80335c48 */

void FUN_80335c48(void)

{
  int *piVar1;
  
  piVar1 = &DAT_8035de44;
  while( true ) {
    if ((piVar1 == (int *)0x0) || ((int *)((int)&PTR_LAB_8035e780 + 3) < piVar1)) goto LAB_80335c9c;
    if (DAT_8030d240 == *piVar1) break;
    piVar1 = piVar1 + 4;
  }
  DAT_80358844 = piVar1;
LAB_80335c9c:
  if (DAT_80358844 != (int *)0x0) {
    FUN_803346e4(DAT_80358844[2]);
    if ((code *)DAT_80358844[3] != (code *)0x0) {
                    /* WARNING: Could not recover jumptable at 0x80335cc4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      (*(code *)DAT_80358844[3])();
      return;
    }
  }
  return;
}


