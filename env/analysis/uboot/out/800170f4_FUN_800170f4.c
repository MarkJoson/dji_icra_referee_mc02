/* 800170f4 FUN_800170f4 */

void FUN_800170f4(int param_1,undefined4 param_2)

{
  if (param_1 < 3) {
                    /* WARNING: Could not recover jumptable at 0x8001711c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (**(code **)(*(int *)(DAT_8002ad20 + param_1 * 4) + 0x24))(param_2);
    return;
  }
  return;
}


