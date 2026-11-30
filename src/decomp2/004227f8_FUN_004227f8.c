/* 004227f8 FUN_004227f8 */

void FUN_004227f8(void)

{
  undefined1 auStack_20 [24];
  
  protocol_sendcfg_receiver(auStack_20,2,7,0x1f);
  if (DAT_0049165c < 3) {
    FUN_004222e4(auStack_20,
                 ((uint)DAT_004498d6 | (uint)DAT_004498d5 << 8 | (uint)LIGHT_DARK << 0x10) << 8,1);
  }
  DAT_0049165c = DAT_0049165c + 1;
  if (DAT_0049165c == -1) {
    DAT_0049165c = 1;
  }
  return;
}


