/* 0042835c com_svrsock_write_rmtool */

void com_svrsock_write_rmtool(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  
  iVar1 = WIFI_GetCurConnSsidType();
  if (iVar1 == 0) {
    return;
  }
  svrsock_send_rmtool(param_1,param_2);
  return;
}


