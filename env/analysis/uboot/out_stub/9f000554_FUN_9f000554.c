/* 9f000554 FUN_9f000554 */

void FUN_9f000554(undefined4 param_1,undefined4 param_2,undefined4 *param_3)

{
  undefined4 *puVar1;
  undefined4 *puVar2;
  int iVar3;
  
  puVar1 = &DAT_9f000000;
  iVar3 = *(int *)(PTR_DAT_9f002fc0 + 0x5ac);
  puVar2 = param_3;
  do {
    *puVar2 = *puVar1;
    puVar1 = puVar1 + 1;
    puVar2 = puVar2 + 1;
  } while ((int)puVar1 <= iVar3 + 0x40000);
                    /* WARNING: Could not recover jumptable at 0x9f0005a4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)(param_3 + 0x16e))();
  return;
}


