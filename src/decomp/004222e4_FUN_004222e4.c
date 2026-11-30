/* 004222e4 FUN_004222e4 */

void FUN_004222e4(undefined4 param_1,undefined4 param_2,undefined1 param_3)

{
  unsigned char __pad16[16]; unsigned char __frame[59];
#define local_10 (*( undefined1 * )( __frame + 0 ))
#define local_f (*( undefined1 * )( __frame + 1 ))
#define local_e (*( undefined1 * )( __frame + 2 ))
#define local_d (*( undefined1 * )( __frame + 3 ))

  local_f = (undefined1)((uint)param_2 >> 0x18);
  local_d = (undefined1)((uint)param_2 >> 8);
  local_e = (undefined1)((uint)param_2 >> 0x10);
  local_10 = param_3;
  protocol_sendcfg_version(param_1,1);
  protocol_sendcfg_attr(param_1,1,0,0,0);
  protocol_send(param_1,0x2b,&local_10,4);
  return;
}


