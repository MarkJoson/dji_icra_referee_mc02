/* 8001afc4 FUN_8001afc4 */

undefined4 FUN_8001afc4(void)

{
  int iVar1;
  int *piVar2;
  int *piVar3;
  int in_k0;
  
  iVar1 = DAT_8002abb4;
  if (*(int *)(DAT_8002abb4 + -0x4910) == 0) {
    piVar2 = (int *)FUN_8001cf14(0x14);
    *(int **)(iVar1 + -0x4910) = piVar2;
    *piVar2 = DAT_8002abb4 + -0x6d2c;
    piVar2[1] = DAT_8002abb4 + -0x6d1c;
    piVar2[4] = 0;
    piVar2[2] = 0;
    piVar2[3] = 1;
    piVar2 = (int *)(DAT_8002abb4 - 0x5d24);
    piVar3 = (int *)(DAT_8002abb4 + -0x5ca0);
    do {
      *piVar2 = *piVar2 + *(int *)(in_k0 + 0x14);
      piVar2 = piVar2 + 3;
    } while (piVar2 < piVar3);
  }
  return 0;
}


