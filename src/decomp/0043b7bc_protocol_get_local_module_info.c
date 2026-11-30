/* 0043b7bc protocol_get_local_module_info */

undefined4 protocol_get_local_module_info(undefined1 *param_1)

{
  byte bVar1;
  
  *param_1 = DAT_00492ea0._0_1_;
  bVar1 = (byte)DAT_00492ea0 & 0xe0;
  param_1[1] = param_1[1] & 0x1f | bVar1;
  param_1[1] = bVar1 | (byte)DAT_00492ea0 & 0x1f;
  return 0;
}


