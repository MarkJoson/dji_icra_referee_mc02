/* 00428318 com_svrsock_read_rmtool */

void com_svrsock_read_rmtool(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  
  iVar1 = WIFI_GetCurConnSsidType();
  if (iVar1 == 0) {
    return;
  }
  svrsock_receive_rmtool(param_1,param_2);
  return;
}


