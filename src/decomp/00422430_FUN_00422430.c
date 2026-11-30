/* 00422430 FUN_00422430 */

void FUN_00422430(void)

{
  int iVar1;
  undefined1 auStack_28 [28];
  
  if ((DAT_0049166c & 1) == 0) {
    protocol_sendcfg_receiver(auStack_28,3,0,0);
    FUN_004222e4(auStack_28,DAT_004913c4,2);
    protocol_sendcfg_receiver(auStack_28,3,1,1);
    FUN_004222e4(auStack_28,DAT_004913c4,2);
    protocol_sendcfg_receiver(auStack_28,3,0,2);
    iVar1 = DAT_004913c4;
  }
  else {
    protocol_sendcfg_receiver(auStack_28,3,0,0);
    iVar1 = ((uint)DAT_004498d6 | (uint)DAT_004498d5 << 8 | (uint)LIGHT_DARK << 0x10) << 8;
    FUN_004222e4(auStack_28,iVar1,2);
    protocol_sendcfg_receiver(auStack_28,3,1,1);
    FUN_004222e4(auStack_28,iVar1,2);
    protocol_sendcfg_receiver(auStack_28,3,0,2);
  }
  FUN_004222e4(auStack_28,iVar1,2);
  if (1 < DAT_0049166c) {
    DAT_00489868 = DAT_00489868 & 0xfeffffff;
  }
  DAT_0049166c = DAT_0049166c + 1;
  if (DAT_0049166c == -1) {
    DAT_0049166c = 1;
  }
  return;
}


