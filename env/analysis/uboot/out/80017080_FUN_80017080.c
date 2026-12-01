/* 80017080 FUN_80017080 */

undefined4 FUN_80017080(int param_1)

{
  undefined4 uVar1;
  
  if (param_1 < 3) {
                    /* WARNING: Could not recover jumptable at 0x800170a8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    uVar1 = (**(code **)(*(int *)(DAT_8002ad20 + param_1 * 4) + 0x28))();
    return uVar1;
  }
  return 0xffffffff;
}


