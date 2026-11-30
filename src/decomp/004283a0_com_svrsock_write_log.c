/* 004283a0 com_svrsock_write_log */

void com_svrsock_write_log(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  
  iVar1 = WIFI_GetCurConnSsidType();
  if (iVar1 == 0) {
    return;
  }
  svrsock_send_rm_log(param_1,param_2);
  return;
}


