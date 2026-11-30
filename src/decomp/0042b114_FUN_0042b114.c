/* 0042b114 FUN_0042b114 */

void FUN_0042b114(undefined4 param_1,int param_2)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  undefined1 auStack_30 [28];
  
  uVar2 = DAT_00489d30;
  uVar1 = *(uint *)(param_2 + 0xf);
  uVar4 = uVar1 << 0x18 | uVar1 >> 0x18 | uVar1 >> 8 & 0xff00 | (uVar1 & 0xff00) << 8;
  FUN_0042af94(DAT_00489d30,uVar4);
  uVar1 = (uint)((int)uVar4 < (int)uVar2);
  DAT_00489d30 = uVar4;
  if (uVar1 != 0) {
    DAT_00489d30 = uVar2;
  }
  uVar4 = *(uint *)(param_2 + 0x13);
  uVar2 = param_2 + 0x17U & 3;
  uVar3 = uVar4 << 0x18 | uVar4 >> 0x18 | (uVar4 & 0xff0000) >> 8 | (uVar4 & 0xff00) << 8;
  uVar4 = param_2 + 0x1aU & 3;
  uVar2 = (*(int_u *)((param_2 + 0x17U) - uVar2) << uVar2 * 8 | uVar1 & 0xffffffffU >> (4 - uVar2) * 8
          ) & -1 << (uVar4 + 1) * 8 | *(uint *)((param_2 + 0x1aU) - uVar4) >> (3 - uVar4) * 8;
  DAT_004918d8 = uVar3 - DAT_004918d4;
  DAT_004918d0 = uVar2 << 0x18 | uVar2 >> 0x18 | (uVar2 & 0xff0000) >> 8 | (uVar2 & 0xff00) << 8;
  DAT_004918d4 = uVar3;
  protocol_sendcfg_receiver(auStack_30,0x80,0,0);
  protocol_sendcfg_version(auStack_30,1);
  protocol_sendcfg_attr(auStack_30,1,0,0,0);
  protocol_send(auStack_30,0x93,param_2 + 0xf,
                (uint)*(byte *)(param_2 + 2) | (*(byte *)(param_2 + 1) & 0xf) << 8);
  return;
}


