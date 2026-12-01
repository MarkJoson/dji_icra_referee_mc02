/* 800170b8 FUN_800170b8 */

void FUN_800170b8(int param_1,char param_2)

{
  if (param_1 < 3) {
                    /* WARNING: Could not recover jumptable at 0x800170e4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (**(code **)(*(int *)(DAT_8002ad20 + param_1 * 4) + 0x20))((int)param_2);
    return;
  }
  return;
}


