/* 00407c8c FUN_00407c8c */

undefined4 FUN_00407c8c(void)

{
  undefined *puVar1;
  int iVar2;
  undefined4 uVar3;
  
  puVar1 = PTR_DAT_00407cd4;
  if (*(int *)PTR_DAT_00407cd4 < 0) {
LAB_00407ca4:
    puVar1 = PTR_DAT_00407cd8;
    if (-1 < *(int *)PTR_DAT_00407cd8) {
      iVar2 = close(*(int *)PTR_DAT_00407cd8);
      if (iVar2 != 0) goto LAB_00407cce;
      *(undefined4 *)puVar1 = 0xffffffff;
    }
    unlink(PTR_s__tmp_rm_deamon_client_00407cdc);
    unlink(PTR_s__tmp_rm_deamon_server_00407ce0);
    uVar3 = 0;
  }
  else {
    iVar2 = close(*(int *)PTR_DAT_00407cd4);
    if (iVar2 == 0) {
      *(undefined4 *)puVar1 = 0xffffffff;
      goto LAB_00407ca4;
    }
LAB_00407cce:
    uVar3 = 0xffffffff;
  }
  return uVar3;
}


