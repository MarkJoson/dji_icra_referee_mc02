/* 0043d9a0 FUN_0043d9a0 */

void FUN_0043d9a0(undefined4 *param_1)

{
  undefined4 *puVar1;
  undefined4 *puVar2;
  
  puVar1 = &DAT_00492ec0;
  while (puVar2 = (undefined4 *)*puVar1, puVar2 < param_1) {
    puVar1 = puVar2;
  }
  if ((undefined4 *)((int)puVar1 + puVar1[1]) == param_1) {
    puVar1[1] = param_1[1] + puVar1[1];
    param_1 = puVar1;
  }
  if (((undefined4 *)((int)param_1 + param_1[1]) == puVar2) && (puVar2 != DAT_00492ebc)) {
    param_1[1] = puVar2[1] + param_1[1];
    puVar2 = *(undefined4 **)*puVar1;
  }
  *param_1 = puVar2;
  if (puVar1 != param_1) {
    *puVar1 = param_1;
  }
  return;
}


