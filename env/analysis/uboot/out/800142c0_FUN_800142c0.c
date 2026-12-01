/* 800142c0 FUN_800142c0 */

void FUN_800142c0(char param_1)

{
  int iVar1;
  undefined4 uVar2;
  code *pcVar3;
  
  iVar1 = DAT_8002abb4;
  if (*(int *)(DAT_8002abb4 + -0x4dac) == 0) {
    if (*DAT_8002acd4 != param_1) {
                    /* WARNING: Could not recover jumptable at 0x80014350. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      (*(code *)*DAT_8002accc)();
      return;
    }
    *(undefined4 *)(DAT_8002abb4 + -0x4dac) = 1;
  }
  else {
    pcVar3 = (code *)*DAT_8002accc;
    uVar2 = FUN_80014020();
    (*pcVar3)(uVar2);
    *(undefined4 *)(iVar1 + -0x4dac) = 0;
  }
  return;
}


