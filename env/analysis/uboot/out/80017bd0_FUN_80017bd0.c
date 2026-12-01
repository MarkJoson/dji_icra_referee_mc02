/* 80017bd0 FUN_80017bd0 */

void FUN_80017bd0(void)

{
  undefined *puVar1;
  undefined4 uVar2;
  int iVar3;
  int in_k0;
  
  uVar2 = FUN_8001cf14(0x10000);
  puVar1 = PTR_DAT_8002ad74;
  *(undefined4 *)PTR_DAT_8002ad74 = uVar2;
  *(undefined **)PTR_PTR_8002ac64 = PTR_FUN_8002ad7c;
  if (*(int *)(in_k0 + 0x1c) == 0) {
    FUN_800173a4(DAT_8002abb4 + -0x7060);
    FUN_80022610(*(undefined4 *)puVar1,0,0x10000);
    FUN_80022634(*(int *)puVar1 + 4,PTR_s_bootargs_board_DJI_RM_WIFI_v2_co_8002ad6c,0x664);
    FUN_80017b50();
    *(undefined4 *)(in_k0 + 0x1c) = 1;
    iVar3 = *(int *)puVar1;
  }
  else {
    FUN_80018600();
    iVar3 = *(int *)puVar1;
  }
  *(int *)(in_k0 + 0x18) = iVar3 + 4;
  return;
}


