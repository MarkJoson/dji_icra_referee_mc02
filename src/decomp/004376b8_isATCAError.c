/* 004376b8 isATCAError */

undefined4 isATCAError(char *param_1)

{
  byte bVar1;
  int iVar2;
  undefined4 uVar3;
  byte bVar4;
  undefined1 auStack_10 [8];
  
  memcpy(auStack_10,&DAT_004736d0,4);
  iVar2 = memcmp(param_1,auStack_10,4);
  uVar3 = 0;
  if ((iVar2 != 0) && (*param_1 == '\x04')) {
    bVar1 = param_1[1];
    if (bVar1 == 0xf) {
      uVar3 = 0xf4;
    }
    else {
      if (bVar1 < 0x10) {
        if (bVar1 == 1) {
          return 0xd1;
        }
        uVar3 = 0xd2;
        bVar4 = 3;
      }
      else {
        if (bVar1 == 0x11) {
          return 0xf3;
        }
        uVar3 = 0xd4;
        bVar4 = 0xff;
      }
      if (bVar1 != bVar4) {
        uVar3 = 0xe1;
      }
    }
  }
  return uVar3;
}


