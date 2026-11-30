/* 0042c7b8 RobotCfgTab_Save */

int RobotCfgTab_Save(undefined1 param_1,void *param_2)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  char *__s;
  undefined1 auStack_158 [332];
  
  if (param_2 == (void *)0x0) {
    iVar3 = -1;
  }
  else {
    memset(auStack_158,0,0x145);
    append_crc16(param_2,0x145);
    uVar1 = FUN_0042c440(param_1);
    param_read(0,uVar1,auStack_158);
    iVar2 = memcmp(auStack_158,param_2,0x145);
    iVar3 = 0;
    if (iVar2 != 0) {
      iVar3 = param_write(0,uVar1,param_2,0x145);
      if (iVar3 < 0) {
        __s = "@@ kamin RobotCfgTab_Save fail.\r";
      }
      else {
        __s = "@@ kamin RobotCfgTab_Save success.\r";
      }
      puts(__s);
    }
  }
  return iVar3;
}


