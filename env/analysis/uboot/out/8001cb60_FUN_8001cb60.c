/* 8001cb60 FUN_8001cb60 */

void FUN_8001cb60(void)

{
  int *piVar2;
  int *piVar1;
  int *piVar3;
  int in_k0;
  
  piVar3 = (int *)(DAT_8002abb4 + -0x5898);
  piVar1 = (int *)(DAT_8002abb4 + -0x5c98);
  do {
    piVar2 = piVar1 + 1;
    *piVar1 = *piVar1 + *(int *)(in_k0 + 0x14);
    piVar1 = piVar2;
  } while (piVar2 != piVar3);
  return;
}


