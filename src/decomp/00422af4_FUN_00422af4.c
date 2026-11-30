/* 00422af4 FUN_00422af4 */

void FUN_00422af4(undefined1 param_1)

{
  undefined1 auStack_28 [24];
  unsigned char __pad16[16]; unsigned char __frame[20];
#define local_10 (*( undefined1 (*)[12] )( __frame + 0 ))
  local_10[0] = param_1;
  protocol_sendcfg_receiver(auStack_28,5,0,0);
  protocol_sendcfg_version(auStack_28,1);
  protocol_sendcfg_attr(auStack_28,1,0,0,0);
  protocol_send(auStack_28,0x1162,local_10,1);
  return;
}


