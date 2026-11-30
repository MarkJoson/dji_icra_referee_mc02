/* 004222e4 FUN_004222e4 */

void FUN_004222e4(undefined4 param_1,undefined4 param_2,undefined1 param_3)

{
  undefined1 local_10;
  undefined1 local_f;
  undefined1 local_e;
  undefined1 local_d;
  
  local_f = (undefined1)((uint)param_2 >> 0x18);
  local_d = (undefined1)((uint)param_2 >> 8);
  local_e = (undefined1)((uint)param_2 >> 0x10);
  local_10 = param_3;
  protocol_sendcfg_version(param_1,1);
  protocol_sendcfg_attr(param_1,1,0,0,0);
  protocol_send(param_1,0x2b,&local_10,4);
  return;
}


