/* 00412200 FUN_00412200 */

void FUN_00412200(void)

{
  bool bVar1;
  bool bVar2;
  undefined4 uVar3;
  int iVar4;
  short sVar5;
  short sVar6;
  short sVar7;
  undefined1 auStack_40 [24];
  undefined1 auStack_28 [12];
  
  IR_init();
  sVar7 = 10;
  WIFI_Init();
  sVar6 = 10;
  uVar3 = sysparam_get_ntp_ip();
  ntp_init(uVar3,0);
  sVar5 = 0x14;
  bVar2 = false;
  coredump_init();
  do {
    if (sVar5 == 10) {
      sVar5 = 9;
      wifi_update_state_pre();
    }
    else {
      if (sVar5 == 0) {
        WIFI_UpdateConnStat();
        iVar4 = WIFI_UpdateConnStat();
        sVar5 = 0x13;
        if (iVar4 != -2) goto LAB_00412298;
        sVar5 = 0xb;
      }
      sVar5 = sVar5 + -1;
    }
LAB_00412298:
    if (sVar6 == 0) {
      sVar6 = 10;
      usb_loop_handler();
    }
    else {
      sVar6 = sVar6 + -1;
    }
    bVar1 = sVar7 == 0;
    sVar7 = sVar7 + -1;
    if (bVar1) {
      sVar7 = 10;
      auStack_28[0] = GameState_GetProgress();
      protocol_sendcfg_receiver(auStack_40,0xff,7,0x1f);
      protocol_send_v0(auStack_40,0x2e,auStack_28,1);
    }
    sleepms(100);
    if (bVar2) {
      bVar2 = false;
    }
    else {
      bVar2 = true;
      IR_UpdateData();
      IR_GetCode();
    }
  } while( true );
}


