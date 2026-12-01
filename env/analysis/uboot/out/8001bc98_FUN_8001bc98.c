/* 8001bc98 FUN_8001bc98 */

int FUN_8001bc98(int param_1)

{
  int iVar1;
  
  if (param_1 + 8U < 8) {
                    /* WARNING: Could not recover jumptable at 0x8001bcc8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    iVar1 = (*(code *)(&_gp_1 + *(int *)(DAT_8002abbc + 0x59a0 + (param_1 + 8U) * 4)))();
    return iVar1;
  }
  return DAT_8002abb4 + -0x6bd8;
}


