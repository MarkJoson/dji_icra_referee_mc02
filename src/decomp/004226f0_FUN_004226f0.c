/* 004226f0 FUN_004226f0 */

void FUN_004226f0(void)

{
  undefined1 auStack_28 [24];
  unsigned char __pad16[16]; unsigned char __frame[16];
#define local_10 (*( undefined4 * )( __frame + 0 ))
  if (DAT_0049166c < 3) {
    local_10 = CONCAT13(DAT_004913c4._0_1_ >> 4,
                        CONCAT12(DAT_004913c4._1_1_ >> 4,
                                 CONCAT11(DAT_004913c4._2_1_ >> 4,(undefined1)local_10)));
    protocol_sendcfg_receiver(auStack_28,3,0,0);
    FUN_004222e4(auStack_28,local_10,1);
    protocol_sendcfg_receiver(auStack_28,3,1,1);
    FUN_004222e4(auStack_28,local_10,1);
    protocol_sendcfg_receiver(auStack_28,3,0,2);
    FUN_004222e4(auStack_28,
                 ((uint)DAT_004498d6 | (uint)DAT_004498d5 << 8 | (uint)LIGHT_DARK << 0x10) << 8,1);
  }
  DAT_0049166c = DAT_0049166c + 1;
  if (DAT_0049166c == -1) {
    DAT_0049166c = 1;
  }
  return;
}


