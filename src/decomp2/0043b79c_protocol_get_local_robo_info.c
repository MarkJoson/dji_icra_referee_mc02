/* 0043b79c protocol_get_local_robo_info */

undefined4 protocol_get_local_robo_info(undefined1 *param_1)

{
  undefined1 uVar1;
  
  uVar1 = DAT_00492ea5;
  *param_1 = DAT_00492ea4;
  param_1[1] = uVar1;
  return 0;
}


