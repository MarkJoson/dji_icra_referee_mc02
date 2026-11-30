/* 00430a78 PowerSetL2PowerBuffer */

void PowerSetL2PowerBuffer(void)

{
  uint uVar1;
  uint *puVar2;
  uint uVar3;
  undefined1 auStack_28 [24];
  unsigned char __pad16[16]; unsigned char __frame[6168];
#define local_10 (*( undefined1 * )( __frame + 0 ))
  undefined1 auStack_f [11];
  
  local_10 = 0;
  uVar3 = HOST_ENDIAN_FLOAT();
  uVar1 = (uint)auStack_f & 3;
  puVar2 = (uint *)(auStack_f + -uVar1);
  *puVar2 = *puVar2 & -1 << (4 - uVar1) * 8 | uVar3 >> uVar1 * 8;
  auStack_f._3_4_ = auStack_f._3_4_ & 0xffffff | uVar3 << 0x18;
  protocol_sendcfg_receiver(auStack_28,0xf,0,0);
  protocol_sendcfg_attr(auStack_28,2,500,1,0);
  protocol_sendcfg_version(auStack_28,1);
  protocol_send(auStack_28,0x1808,&local_10,5);
  return;
}


