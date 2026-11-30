/* 0042a3bc FUN_0042a3bc */

void FUN_0042a3bc(undefined4 param_1,undefined1 *param_2,undefined2 *param_3)

{
  int iVar1;
  undefined1 uVar2;
  int iVar3;
  
  WIFI_StartScanSsid();
  iVar1 = WIFI_GetScanStatus();
  uVar2 = 1;
  if (iVar1 == 2) {
    iVar1 = 0;
    do {
      iVar3 = iVar1 + 1;
      WIFI_GetScanSsid(iVar1);
      iVar1 = iVar3;
    } while (iVar3 != 0x10);
    uVar2 = 0;
  }
  *param_3 = 1;
  *param_2 = uVar2;
  return;
}


