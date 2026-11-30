/* 00444e90 req_get_modules_num */

void req_get_modules_num(undefined4 param_1,int param_2)

{
  undefined1 auStack_28 [24];
  unsigned char __pad16[16]; unsigned char __frame[250];
#define local_10 (*( undefined2 * )( __frame + 0 ))
#define local_e (*( undefined2 * )( __frame + 2 ))

  local_10 = DAT_01897992;
  local_e = DAT_01897990;
  protocol_sendcfg_receiver
            (auStack_28,*(undefined1 *)(param_2 + 8),*(byte *)(param_2 + 9) >> 5,
             *(byte *)(param_2 + 9) & 0x1f);
  protocol_send_v0(auStack_28,0xea,&local_10,4);
  return;
}


