/* 0042aef8 ServerTestDownlinkRetryHook */

void ServerTestDownlinkRetryHook(int param_1)

{
  byte bVar1;
  byte bVar2;
  int iVar3;
  int iVar4;
  
  iVar4 = *(int_u *)(param_1 + 8);
  iVar3 = ((uint)(*(ushort *)(iVar4 + 0x1b) >> 8) | (uint)*(ushort *)(iVar4 + 0x1b) << 8) + 1;
  *(char *)(iVar4 + 0x1c) = (char)((uint)iVar3 >> 8);
  bVar1 = *(byte *)(iVar4 + 1);
  *(char *)(iVar4 + 0x1b) = (char)((uint)(iVar3 * 0x100) >> 8);
  bVar2 = *(byte *)(iVar4 + 2);
  append_crc8(iVar4,4);
  append_crc16(iVar4,((ushort)bVar1 | (bVar2 & 0xf) << 8) + 0x11);
  return;
}


