/* 80015740 FUN_80015740 */

undefined4 FUN_80015740(undefined4 param_1,undefined4 param_2,int param_3,int param_4)

{
  undefined4 uVar1;
  uint uVar2;
  
  if ((param_3 == 1) || (uVar2 = (int)**(char **)(param_4 + 4) - 99U & 0xff, 0x11 < uVar2)) {
    (*(code *)PTR_FUN_8002abec)(param_1);
    return 1;
  }
                    /* WARNING: Could not recover jumptable at 0x800157c8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  uVar1 = (*(code *)(&_gp_1 + *(int *)(DAT_8002abbc + 0x5920 + uVar2 * 4)))();
  return uVar1;
}


