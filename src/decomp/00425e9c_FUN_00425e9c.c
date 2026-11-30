/* 00425e9c FUN_00425e9c */

void FUN_00425e9c(undefined4 param_1,int param_2)

{
  uint uVar1;
  undefined1 auStack_28 [24];
  unsigned char __pad16[16]; unsigned char __frame[16];
#define local_10 (*( uint (*)[2] )( __frame + 0 ))
  uVar1 = get_country_code();
  local_10[0] = uVar1 << 0x18 | uVar1 >> 0x18 | uVar1 >> 8 & 0xff00 | (uVar1 & 0xff00) << 8;
  protocol_sendcfg_receiver
            (auStack_28,*(undefined1 *)(param_2 + 8),*(byte *)(param_2 + 9) >> 5,
             *(byte *)(param_2 + 9) & 0x1f);
  protocol_send_v0(auStack_28,0x1407,local_10,4);
  return;
}


