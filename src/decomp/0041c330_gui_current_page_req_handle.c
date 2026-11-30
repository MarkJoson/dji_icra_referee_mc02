/* 0041c330 gui_current_page_req_handle */

void gui_current_page_req_handle(undefined4 param_1,int param_2)

{
  undefined4 *puVar1;
  int iVar2;
  uint uVar3;
  char *__dest;
  char acStack_1d0 [20];
  char acStack_1bc [400];
  unsigned char __pad16[16]; unsigned char __frame[17];
#define local_2c (*( undefined1 * )( __frame + 0 ))
#define local_2b (*( undefined1 * )( __frame + 1 ))

  undefined1 auStack_28 [24];
  
  memset(acStack_1d0,0,0x1a6);
  __dest = acStack_1bc;
  puVar1 = (undefined4 *)UiPageGetCurrent();
  strncpy(acStack_1d0,(char *)*puVar1,0x13);
  for (uVar3 = 0; iVar2 = UiPageGetCurrent(), uVar3 < *(byte *)(iVar2 + 5); uVar3 = uVar3 + 1) {
    iVar2 = UiPageGetCurrent();
    strncpy(__dest,*(char **)(iVar2 + (uVar3 + 4) * 4 + 4),0x13);
    __dest = __dest + 0x14;
  }
  iVar2 = UiPageGetCurrent();
  local_2c = *(undefined1 *)(iVar2 + 4);
  iVar2 = UiPageGetCurrent();
  local_2b = *(undefined1 *)(iVar2 + 5);
  protocol_sendcfg_receiver
            (auStack_28,*(undefined1 *)(param_2 + 8),*(byte *)(param_2 + 9) >> 5,
             *(byte *)(param_2 + 9) & 0x1f);
  protocol_send_v0(auStack_28,0x1411,acStack_1d0,0x1a6);
  return;
}


