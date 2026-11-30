/* 00422a40 FUN_00422a40 */

/* WARNING: Removing unreachable block (ram,0x00422aa8) */

void FUN_00422a40(void)

{
  undefined1 auStack_28 [28];
  
  protocol_sendcfg_receiver(auStack_28,2,7,0x1f);
  if (DAT_0049165c == 0) {
    FUN_004222e4(auStack_28,DAT_004913c4,0);
    FUN_004229d0(auStack_28,DAT_004913c4);
  }
  if (DAT_0049165c % 10 == 0) {
    FUN_004229d0(auStack_28,LIGHT_PURPLE);
  }
  DAT_0049165c = DAT_0049165c + 1;
  if (DAT_0049165c == -1) {
    DAT_0049165c = 1;
  }
  return;
}


