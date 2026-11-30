/* 0042b98c FUN_0042b98c */

void FUN_0042b98c(undefined4 param_1,int param_2)

{
  int iVar1;
  ushort uVar2;
  undefined1 auStack_20 [24];
  
  if ((ushort)(*(ushort *)(param_2 + 0xf) >> 8 | *(ushort *)(param_2 + 0xf) << 8) == 0x301) {
    iVar1 = FUN_0042b90c(*(ushort *)(param_2 + 0x13) >> 8 | *(ushort *)(param_2 + 0x13) << 8);
    if (iVar1 == 0) {
      return;
    }
    iVar1 = FUN_0042b90c(*(ushort *)(param_2 + 0x15) >> 8 | *(ushort *)(param_2 + 0x15) << 8);
    if (iVar1 == 0) {
      return;
    }
    uVar2 = *(ushort *)(param_2 + 0x11) >> 8 | *(ushort *)(param_2 + 0x11) << 8;
    if (0x2ff < uVar2) {
      return;
    }
    if (uVar2 < 0x200) {
      if (uVar2 < 0x105) {
        if (uVar2 < 0x100) {
          return;
        }
      }
      else if (uVar2 != 0x110) {
        return;
      }
    }
  }
  protocol_sendcfg_receiver(auStack_20,0x80,0,0);
  protocol_sendcfg_version(auStack_20,1);
  protocol_sendcfg_attr(auStack_20,1,0,0,0);
  protocol_send(auStack_20,0x29,param_2 + 0xf,
                (uint)*(byte *)(param_2 + 2) | (*(byte *)(param_2 + 1) & 0xf) << 8);
  return;
}


