/* 0042b018 FUN_0042b018 */

void FUN_0042b018(undefined4 param_1,int param_2)

{
  uint uVar1;
  ushort *puVar2;
  ushort *puVar3;
  undefined1 auStack_28 [28];
  
  uVar1 = *(uint *)(param_2 + 0xf);
  FUN_0042af94(DAT_00489d30,
               (uVar1 << 0x18 | uVar1 >> 0x18 | uVar1 >> 8 & 0xff00 | (uVar1 & 0xff00) << 8) - 1);
  DAT_00489d30 = 0xffffffff;
  puVar2 = &DAT_00491b62;
  do {
    puVar3 = puVar2 + 1;
    *puVar2 = *puVar2 >> 8 | *puVar2 << 8;
    puVar2 = puVar3;
  } while (puVar3 != (ushort *)&DAT_00491cd8);
  protocol_sendcfg_receiver(auStack_28,0x80,0,0);
  protocol_sendcfg_version(auStack_28,1);
  protocol_sendcfg_attr(auStack_28,1,0,0,0);
  protocol_send(auStack_28,0x94,&DAT_00491b58,0x1ef);
  memset(&DAT_00491b58,0,0x180);
  return;
}


