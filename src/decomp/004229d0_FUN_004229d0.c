/* 004229d0 FUN_004229d0 */

void FUN_004229d0(undefined4 param_1,undefined4 param_2)

{
  unsigned char __pad16[16]; unsigned char __frame[40];
#define local_10 (*( undefined1 * )( __frame + 0 ))
#define local_f (*( undefined1 * )( __frame + 1 ))
#define local_e (*( undefined1 * )( __frame + 2 ))

  local_10 = (undefined1)((uint)param_2 >> 0x18);
  local_e = (undefined1)((uint)param_2 >> 8);
  local_f = (undefined1)((uint)param_2 >> 0x10);
  protocol_sendcfg_version(param_1,1);
  protocol_sendcfg_attr(param_1,1,0,0,0);
  protocol_send(param_1,6,&local_10,4);
  return;
}


