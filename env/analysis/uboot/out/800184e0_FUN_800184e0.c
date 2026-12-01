/* 800184e0 FUN_800184e0 */

undefined4 FUN_800184e0(void)

{
  undefined *puVar1;
  int iVar2;
  int in_k0;
  
  puVar1 = PTR_DAT_8002ad74;
  iVar2 = FUN_80022320(*(int *)PTR_DAT_8002ad74 + 4,0xfffc);
  if (iVar2 == **(int **)puVar1) {
    *(int **)(in_k0 + 0x18) = *(int **)puVar1 + 1;
    *(undefined4 *)(in_k0 + 0x1c) = 1;
  }
  else {
    *(undefined **)(in_k0 + 0x18) = PTR_s_bootargs_board_DJI_RM_WIFI_v2_co_8002ad6c;
    *(undefined4 *)(in_k0 + 0x1c) = 0;
  }
  return 0;
}


