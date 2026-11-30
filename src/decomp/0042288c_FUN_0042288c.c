/* 0042288c FUN_0042288c */

/* WARNING: Removing unreachable block (ram,0x004228ac) */

void FUN_0042288c(void)

{
  uint uVar1;
  undefined4 uVar2;
  undefined1 uVar3;
  uint uVar4;
  undefined1 auStack_30 [24];
  unsigned char __pad16[16]; unsigned char __frame[16];
#define local_18 (*( undefined4 * )( __frame + 0 ))
  uVar4 = DAT_0049166c % 10 - 5;
  uVar1 = (int)uVar4 >> 0x1f;
  uVar2 = __floatsisf(((uVar1 ^ uVar4) - uVar1) * 0x80);
  uVar2 = __divsf3(uVar2,DAT_004472d0);
  uVar3 = __fixunssfsi(uVar2);
  local_18._1_3_ = (uint3)CONCAT11(uVar3,(undefined1)local_18);
  local_18 = CONCAT13(uVar3,local_18._1_3_);
  if ((DAT_00491674 & 1) != 0) {
    protocol_sendcfg_receiver(auStack_30,3,0,0);
    FUN_004222e4(auStack_30,local_18,1);
  }
  if ((DAT_00491674 & 4) != 0) {
    protocol_sendcfg_receiver(auStack_30,3,1,1);
    FUN_004222e4(auStack_30,local_18,1);
  }
  if ((DAT_00491674 & 0x10) != 0) {
    protocol_sendcfg_receiver(auStack_30,3,0,2);
    FUN_004222e4(auStack_30,local_18,1);
  }
  DAT_0049166c = DAT_0049166c + 1;
  if (DAT_0049166c == -1) {
    DAT_0049166c = 1;
  }
  return;
}


