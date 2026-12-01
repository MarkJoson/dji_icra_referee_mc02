/* 80017048 FUN_80017048 */

undefined4 FUN_80017048(int param_1)

{
  undefined4 uVar1;
  
  if (param_1 < 3) {
                    /* WARNING: Could not recover jumptable at 0x80017070. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    uVar1 = (**(code **)(*(int *)(DAT_8002ad20 + param_1 * 4) + 0x2c))();
    return uVar1;
  }
  return 0xffffffff;
}


