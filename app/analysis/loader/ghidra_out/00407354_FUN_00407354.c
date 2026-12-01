/* 00407354 FUN_00407354 */

undefined4 FUN_00407354(void)

{
  undefined *puVar1;
  int iVar2;
  undefined4 uVar3;
  
  puVar1 = PTR_DAT_00407378;
  if ((*(int *)PTR_DAT_00407378 < 0) || (iVar2 = close(*(int *)PTR_DAT_00407378), iVar2 != 0)) {
    uVar3 = 0xffffffff;
  }
  else {
    *(undefined4 *)puVar1 = 0xffffffff;
    uVar3 = 0;
  }
  return uVar3;
}


