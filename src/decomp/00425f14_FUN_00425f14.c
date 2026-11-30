/* 00425f14 FUN_00425f14 */

void FUN_00425f14(undefined4 param_1,int param_2)

{
  uint uVar1;
  int iVar2;
  undefined1 auStack_28 [24];
  unsigned char __pad16[16]; unsigned char __frame[16];
#define local_10 (*( undefined1 (*)[8] )( __frame + 0 ))
  uVar1 = *(uint *)(param_2 + 0xf);
  uVar1 = uVar1 << 0x18 | uVar1 >> 0x18 | uVar1 >> 8 & 0xff00 | (uVar1 & 0xff00) << 8;
  *(uint *)(param_2 + 0xf) = uVar1;
  local_10[0] = 0;
  iVar2 = set_country_code(uVar1,1);
  if (iVar2 != *(int_u *)(param_2 + 0xf)) {
    local_10[0] = 1;
  }
  set_country_code(*(int_u *)(param_2 + 0xf),0);
  protocol_sendcfg_receiver
            (auStack_28,*(undefined1 *)(param_2 + 8),*(byte *)(param_2 + 9) >> 5,
             *(byte *)(param_2 + 9) & 0x1f);
  protocol_send_v0(auStack_28,0x1406,local_10,1);
  return;
}


