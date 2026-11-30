/* 00418b40 UiTips */

void UiTips(undefined4 param_1,char *param_2,undefined4 param_3,char param_4)

{
  size_t sVar1;
  int iVar2;
  char *pcVar3;
  uint uVar4;
  
  sVar1 = strlen(param_2);
  uVar4 = sVar1 * 6 & 0xffff;
  oled_clear_ll(0);
  if (uVar4 < 0x81) {
    iVar2 = (int)(0x80 - uVar4) >> 1;
    pcVar3 = param_2;
  }
  else {
    pcVar3 = param_2 + 0x15;
    buffer_TextPrintf(1,0,0xc,0,&DAT_00446620,param_2);
    iVar2 = 0;
  }
  buffer_TextPrintf(1,iVar2,0x18,0,"%s",pcVar3);
  FUN_004164d8(param_3,(int)param_4);
  UiPageSetEvent(param_1,1);
  return;
}


