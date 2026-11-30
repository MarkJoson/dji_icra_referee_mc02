/* 00445bc8 set_module_obse_send_frequency */

void set_module_obse_send_frequency(undefined4 param_1,int param_2)

{
  uint uVar1;
  byte bVar2;
  undefined1 auStack_28 [24];
  unsigned char __pad16[16]; unsigned char __frame[20];
#define local_10 (*( undefined1 (*)[12] )( __frame + 0 ))
  local_10[0] = 0;
  if (DAT_0189798c == 0) {
    local_10[0] = 7;
  }
  else {
    uVar1 = (uint)*(ushort *)(param_2 + 0xf);
    if (uVar1 < 0x1e) {
      if ((&DAT_0189799a)[uVar1 * 8] == 0) {
        local_10[0] = 9;
      }
      else {
        bVar2 = *(byte *)(param_2 + 0x11);
        if (0x32 < bVar2) {
          bVar2 = 0x32;
        }
        (&DAT_0189799d)[uVar1 * 0x10] = bVar2;
      }
    }
    else {
      local_10[0] = 1;
    }
  }
  protocol_sendcfg_receiver
            (auStack_28,*(undefined1 *)(param_2 + 8),*(byte *)(param_2 + 9) >> 5,
             *(byte *)(param_2 + 9) & 0x1f);
  protocol_send_v0(auStack_28,0xee,local_10,1);
  return;
}


