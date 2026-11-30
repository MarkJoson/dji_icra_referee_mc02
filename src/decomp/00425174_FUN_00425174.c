/* 00425174 FUN_00425174 */

void FUN_00425174(void)

{
  int iVar1;
  
  iVar1 = RobotState_GetWorkMode();
  if (iVar1 == 0) {
    if (DAT_0049162c == 0) {
      FUN_00422af4(1);
    }
    else if (DAT_0049162c < 0x1e) {
      FUN_004250b4(DAT_004913c4,(DAT_0049162c & 0x7f) << 1);
    }
    DAT_0049162c = DAT_0049162c + 1;
    if (DAT_0049162c == 0xffffffff) {
      DAT_0049162c = 0x1e;
    }
  }
  return;
}


