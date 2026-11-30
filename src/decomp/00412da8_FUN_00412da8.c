/* 00412da8 FUN_00412da8 */

void FUN_00412da8(undefined4 param_1,int param_2)

{
  ntp_set_server_main(*(undefined4 *)(param_2 + 0xf));
  sysparam_set_ntp_ip(*(undefined4 *)(param_2 + 0xf));
  DAT_0048a8bd = 1;
  return;
}


