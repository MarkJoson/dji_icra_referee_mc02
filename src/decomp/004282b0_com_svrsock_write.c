/* 004282b0 com_svrsock_write */

void com_svrsock_write(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  
  iVar1 = WIFI_GetCurConnSsidType();
  if (iVar1 == 0) {
    return;
  }
  svrsock_send(param_1,param_2);
  return;
}


