/* 0042bae4 FUN_0042bae4 */

/* WARNING: Removing unreachable block (ram,0x0042bb38) */

void FUN_0042bae4(undefined4 param_1,int param_2)

{
  uint uVar1;
  uint uVar2;
  ulonglong uVar3;
  undefined8 uVar4;
  undefined1 auStack_20 [24];
  
  if ((ushort)(*(ushort *)(param_2 + 0xf) >> 8 | *(ushort *)(param_2 + 0xf) << 8) == 1) {
    uVar3 = ntp_timestamp_ms();
    if (uVar3 < 0xd5119ee8c9) {
      *(undefined4 *)(param_2 + 0x18) = 0;
      *(undefined4 *)(param_2 + 0x14) = 0;
    }
    else {
      uVar4 = ntp_timestamp_ms();
      uVar1 = (uint)((ulonglong)uVar4 >> 0x20);
      uVar2 = (uint)uVar4;
      *(uint *)(param_2 + 0x18) =
           uVar1 << 0x18 | uVar1 >> 0x18 | (uVar1 & 0xff0000) >> 8 | (uVar1 & 0xff00) << 8;
      *(uint *)(param_2 + 0x14) =
           uVar2 << 0x18 | uVar2 >> 0x18 | (uVar2 & 0xff0000) >> 8 | (uVar2 & 0xff00) << 8;
    }
  }
  protocol_sendcfg_receiver(auStack_20,0xf,0,0);
  protocol_sendcfg_version(auStack_20,1);
  protocol_sendcfg_attr(auStack_20,1,0,0,0);
  protocol_send(auStack_20,0x1801,param_2 + 0xf,
                (uint)*(byte *)(param_2 + 2) | (*(byte *)(param_2 + 1) & 0xf) << 8);
  return;
}


