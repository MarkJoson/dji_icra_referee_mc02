/* 00428264 com_svrsock_read */

void com_svrsock_read(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  
  iVar1 = WIFI_GetCurConnSsidType();
  if (iVar1 == 0) {
    return;
  }
  svrsock_receive(param_1,param_2,param_3);
  return;
}


