/* 00422678 FUN_00422678 */

void FUN_00422678(void)

{
  undefined1 auStack_20 [24];
  
  protocol_sendcfg_receiver(auStack_20,4,0,0);
  if (DAT_0049164c < 3) {
    FUN_004222e4(auStack_20,LIGHT_WHITE,1);
  }
  DAT_0049164c = DAT_0049164c + 1;
  if (DAT_0049164c == -1) {
    DAT_0049164c = 1;
  }
  return;
}


