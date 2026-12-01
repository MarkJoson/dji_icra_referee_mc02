/* 80010030 FUN_80010030 */

void FUN_80010030(undefined4 param_1,undefined4 param_2,undefined4 *param_3)

{
  undefined4 *puVar1;
  undefined4 *puVar2;
  int iVar3;
  
  puVar1 = (undefined4 *)&LAB_80010000;
  iVar3 = *(int *)(PTR_LAB_8002abac + 0x80);
  puVar2 = param_3;
  do {
    *puVar2 = *puVar1;
    puVar1 = puVar1 + 1;
    puVar2 = puVar2 + 1;
  } while ((int)puVar1 <= iVar3);
                    /* WARNING: Could not recover jumptable at 0x80010078. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)(param_3 + 0x23))();
  return;
}


