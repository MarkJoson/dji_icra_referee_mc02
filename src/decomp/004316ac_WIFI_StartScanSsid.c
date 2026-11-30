/* 004316ac WIFI_StartScanSsid */

void WIFI_StartScanSsid(void)

{
  uint uVar1;
  uint uVar2;
  char *pcVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  unsigned char __pad16[16]; unsigned char __frame[536];
#define local_240 (*( char (*)[528] )( __frame + 0 ))
  char acStack_30 [24];
  
  pthread_mutex_lock((pthread_mutex_t *)&DAT_0048a2a4);
  DAT_0048a058 = 1;
  pcVar3 = &DAT_0048a060;
  do {
    pcVar3 = strcpy(pcVar3,"...");
    pcVar3 = pcVar3 + 0x20;
  } while (pcVar3 != s_uNkNoWn1297nxiFwp2Lk_0048a260);
  if (DAT_004922b0 == 0) {
    uVar1 = wifi_scan_ssid(local_240,0x210);
  }
  else {
    memcpy(acStack_30,"Test1\r\nTest2\r\nTest3\r\n",0x16);
    strncpy(local_240,acStack_30,0x210);
    uVar1 = strlen(acStack_30);
  }
  if ((int)uVar1 < 1) {
    strcpy(&DAT_0048a060,"something wrong.");
  }
  else {
    uVar5 = 0;
    pcVar3 = local_240;
    uVar2 = 0;
    for (uVar6 = 0; uVar6 < (uVar1 & 0xffff); uVar6 = uVar6 + 1 & 0xff) {
      iVar4 = uVar5 * 0x20;
      if (*pcVar3 == '\n') {
        uVar5 = uVar5 + 1 & 0xff;
        (&DAT_0048a060)[iVar4 + uVar2] = 0;
        if (0xf < uVar5) goto LAB_00431830;
        uVar7 = 0;
      }
      else {
        uVar7 = uVar2 + 1 & 0xff;
        (&DAT_0048a060)[iVar4 + uVar2] = *pcVar3;
        if (0x1f < uVar7) {
          uVar7 = 0x1f;
        }
      }
      pcVar3 = pcVar3 + 1;
      uVar2 = uVar7;
    }
    if (uVar2 < 0x20) {
      (&DAT_0048a060)[uVar5 * 0x20 + uVar2] = 0;
    }
  }
LAB_00431830:
  DAT_0048a058 = 2;
  pthread_mutex_unlock((pthread_mutex_t *)&DAT_0048a2a4);
  return;
}


