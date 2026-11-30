/* 004283e4 com_svrsock_write_log_binary */

void com_svrsock_write_log_binary(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  
  iVar1 = WIFI_GetCurConnSsidType();
  if (iVar1 == 0) {
    return;
  }
  svrsock_send_rm_log_binary(param_1,param_2);
  return;
}


