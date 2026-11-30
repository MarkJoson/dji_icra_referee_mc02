/* 004165dc FUN_004165dc */

void FUN_004165dc(int param_1)

{
  int iVar1;
  char *pcVar2;
  undefined4 uVar3;
  char *param0;
  double in_stack_ffffffe8;
  
  iVar1 = WIFI_GetCurConnSsidType();
  if ((iVar1 == 0) || (iVar1 = WIFI_GetCurConnSsidType(), iVar1 == 5)) {
    param0 = *(char **)(param_1 + 0x14);
    pcVar2 = (char *)WIFI_GetCurSsid();
    sprintf(param0,"SSID:%s",pcVar2);
  }
  else {
    strcpy(*(char **)(param_1 + 0x14),"SSID:********");
  }
  pcVar2 = *(char **)(param_1 + 0x18);
  iVar1 = WIFI_GetCurSignal();
  sprintf(pcVar2,"Signal:%2d dBm",iVar1);
  pcVar2 = *(char **)(param_1 + 0x1c);
  uVar3 = WIFI_GetCurRssi();
  uVar3 = __floatunsisf(uVar3);
  uVar3 = __divsf3(uVar3,DAT_004472c4);
  __extendsfdf2(uVar3);
  sprintf(pcVar2,"Rssi:%3.2f",in_stack_ffffffe8);
  pcVar2 = *(char **)(param_1 + 0x20);
  iVar1 = WIFI_GetCurRate();
  sprintf(pcVar2,"Rate:%3d MBit/s",iVar1);
  UiPageSetEvent(param_1,2);
  CommonUiRefresh(param_1);
  return;
}


