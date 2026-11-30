/* 00426008 FUN_00426008 */

void FUN_00426008(undefined4 param_1,int param_2)

{
  int iVar1;
  undefined1 auStack_38 [24];
  char acStack_20 [20];
  unsigned char __pad16[16]; unsigned char __frame[16];
#define local_c (*( undefined1 (*)[4] )( __frame + 0 ))
  local_c[0] = 0;
  sprintf(acStack_20,"%02x:%02x:%02x:%02x:%02x:%02x",(uint)*(byte *)(param_2 + 0xf),
          (uint)*(byte *)(param_2 + 0x10),(uint)*(byte *)(param_2 + 0x11),
          (uint)*(byte *)(param_2 + 0x12),(uint)*(byte *)(param_2 + 0x13),
          (uint)*(byte *)(param_2 + 0x14));
  wifi_set_mac(acStack_20,0);
  iVar1 = wifi_set_mac(acStack_20,1);
  if (iVar1 != 0) {
    local_c[0] = 1;
  }
  protocol_sendcfg_receiver
            (auStack_38,*(undefined1 *)(param_2 + 8),*(byte *)(param_2 + 9) >> 5,
             *(byte *)(param_2 + 9) & 0x1f);
  protocol_send_v0(auStack_38,0x1401,local_c,1);
  return;
}


