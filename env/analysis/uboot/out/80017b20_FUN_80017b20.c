/* 80017b20 FUN_80017b20 */

undefined1 FUN_80017b20(int param_1)

{
  undefined *puVar1;
  int in_k0;
  
  if (*(int *)(in_k0 + 0x1c) == 0) {
    puVar1 = PTR_s_bootargs_board_DJI_RM_WIFI_v2_co_8002ad6c;
  }
  else {
    puVar1 = *(undefined **)(in_k0 + 0x18);
  }
  return puVar1[param_1];
}


