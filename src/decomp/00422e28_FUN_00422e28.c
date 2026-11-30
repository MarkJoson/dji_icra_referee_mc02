/* 00422e28 FUN_00422e28 */

/* WARNING: Removing unreachable block (ram,0x00422e64) */

void FUN_00422e28(void)

{
  undefined1 auStack_28 [28];
  
  protocol_sendcfg_receiver(auStack_28,4,0,0);
  if (DAT_0049164c % 10 == 0) {
    FUN_004222e4(auStack_28,DAT_004913c4,0);
    FUN_00422b5c(auStack_28,DAT_004913c4);
  }
  DAT_0049164c = DAT_0049164c + 1;
  if (DAT_0049164c == -1) {
    DAT_0049164c = 1;
  }
  return;
}


