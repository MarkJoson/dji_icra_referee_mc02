/* 8001f44c FUN_8001f44c */

void FUN_8001f44c(int param_1,char param_2,int param_3)

{
  char *pcVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  char cVar5;
  char *pcVar6;
  uint uVar7;
  
  param_2 = param_2 * '\x06';
  uVar4 = param_1 * 0xc & 0xfc;
  pcVar6 = PTR_DAT_8002ae58 + (param_3 - 0x20U & 0xff) * 0xc;
  iVar3 = 0;
  pcVar1 = pcVar6;
  uVar2 = uVar4;
  do {
    cVar5 = *pcVar1;
    uVar7 = uVar2 + 8;
    do {
      FUN_8001f38c((int)param_2,(int)(char)uVar2,cVar5 < '\0');
      uVar2 = uVar2 + 1 & 0xff;
      cVar5 = cVar5 << 1;
      if (uVar2 - uVar4 == 0xc) {
        param_2 = param_2 + '\x01';
        uVar2 = uVar4;
        break;
      }
    } while (uVar2 != (uVar7 & 0xff));
    iVar3 = iVar3 + 1;
    pcVar1 = pcVar6 + iVar3;
    if (iVar3 == 0xc) {
      return;
    }
  } while( true );
}


