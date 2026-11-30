/* 004166f4 FUN_004166f4 */

void FUN_004166f4(int param_1)

{
  int iVar1;
  undefined1 *puVar2;
  uint uVar3;
  char *param6;
  char *param0;
  undefined1 auStack_38 [24];
  
  iVar1 = UiPageGetEvent(param_1,0x10);
  if (iVar1 != 0) {
    memset(&DAT_0048b1c0,0,0xa8);
    memset(&DAT_0048b100,0,0xc0);
    protocol_sendcfg_receiver(auStack_38,0xff,7,0x1f);
    protocol_sendcfg_attr(auStack_38,1,0,0,0);
    protocol_sendcfg_version(auStack_38,1);
    protocol_send(auStack_38,0x39a0,0,0);
    UiPageCleanEvent(param_1,0x10);
  }
  iVar1 = UiPageGetEvent(param_1,4);
  if (iVar1 != 0) {
    if (*(char *)(param_1 + 4) == '\x01') {
      puVar2 = LINE_NAME_SET_DISPLAY_VERSION;
      if (*(undefined1 **)(param_1 + 0x14) == LINE_NAME_SET_DISPLAY_VERSION) {
        puVar2 = LINE_NAME_SET_DISPLAY_NAME;
      }
      *(undefined1 **)(param_1 + 0x14) = puVar2;
    }
    UiPageCleanEvent(param_1,4);
    UiPageSetEvent(param_1,0x10);
  }
  if (DAT_0048b0fd != '\0') {
    DAT_0048b0fd = '\0';
    *(undefined1 *)(param_1 + 5) = 1;
    param0 = &DAT_0048b100;
    param6 = (char *)0x48b465;
    iVar1 = 0;
    do {
      if (param6[-5] != '\0') {
        if (*(undefined1 **)(param_1 + 0x14) == LINE_NAME_SET_DISPLAY_VERSION) {
          snprintf(param0,0x18,"%02X-%X-%X:%s",(uint)(byte)param6[0xe],
                   (uint)((byte)(&DAT_0048b1d4)[iVar1 * 0x15] >> 5),
                   (byte)(&DAT_0048b1d4)[iVar1 * 0x15] & 0x1f,param6);
        }
        else {
          uVar3 = *(uint *)((int)&DAT_0048b1c1 + iVar1 * 0x15);
          snprintf(param0,0x18,"%02X-%X-%X:V%d:%d:%d:%d",(uint)(byte)param6[0xe],
                   (uint)((byte)(&DAT_0048b1d4)[iVar1 * 0x15] >> 5),
                   (byte)(&DAT_0048b1d4)[iVar1 * 0x15] & 0x1f,uVar3 & 0xff,(uVar3 & 0xff00) >> 8,
                   (uVar3 >> 8 & 0xff00) >> 8,uVar3 >> 0x18);
        }
        *(char *)(param_1 + 5) = *(char *)(param_1 + 5) + '\x01';
      }
      iVar1 = iVar1 + 1;
      param0 = param0 + 0x18;
      param6 = param6 + 0x15;
    } while (iVar1 != 8);
    UiPageSetEvent(param_1,1);
  }
  CommonUiRefresh(param_1);
  return;
}


