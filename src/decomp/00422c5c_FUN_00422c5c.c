/* 00422c5c FUN_00422c5c */

void FUN_00422c5c(void)

{
  undefined1 auStack_20 [24];
  
  protocol_sendcfg_receiver(auStack_20,4,0,0);
  if (DAT_0049164c < 3) {
    FUN_00422b5c(auStack_20,DAT_004913c4);
  }
  DAT_0049164c = DAT_0049164c + 1;
  if (DAT_0049164c == -1) {
    DAT_0049164c = 1;
  }
  return;
}


