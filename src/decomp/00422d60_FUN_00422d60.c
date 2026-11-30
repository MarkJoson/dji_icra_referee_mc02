/* 00422d60 FUN_00422d60 */

void FUN_00422d60(void)

{
  undefined1 auStack_20 [24];
  
  protocol_sendcfg_receiver(auStack_20,4,0,0);
  if (DAT_0049164c < 2) {
    FUN_00422b5c(auStack_20,
                 ((uint)DAT_004498d6 | (uint)DAT_004498d5 << 8 | (uint)LIGHT_DARK << 0x10) << 8);
  }
  else if ((DAT_0049164c == 2) && (FUN_00422b5c(auStack_20,DAT_004913c4), 1 < DAT_0049164c)) {
    DAT_0049164c = 0;
  }
  DAT_0049164c = DAT_0049164c + 1;
  if (DAT_0049164c == -1) {
    DAT_0049164c = 1;
  }
  return;
}


