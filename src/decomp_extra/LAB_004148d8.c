/* LAB_004148d8 */

void rfid_push_forward_handle(undefined4 param_1,int param_2,undefined4 param_3,int_u *param_4)

{
  longlong lVar1;
  void *pvVar2;
  uint uVar3;
  uint uVar4;
  undefined1 auStack_18 [8];
  uint uStack_10;
  uint uStack_c;
  
  pvVar2 = memcpy(auStack_18,(void *)(param_2 + 0xf),8);
  if (param_4 == (int_u *)0x0) {
    uStack_c = 0;
    uStack_10 = 0;
  }
  else {
    lVar1 = (longlong)*param_4 * 1000000 + (longlong)param_4[1];
    uVar4 = (uint)lVar1;
    uVar3 = (uint)((ulonglong)lVar1 >> 0x20);
    uStack_10 = uVar4 * 0x1000000 | uVar4 >> 0x18 | (uVar4 & 0xff0000) >> 8 | (uVar4 & 0xff00) << 8;
    uStack_c = uVar3 * 0x1000000 | uVar3 >> 0x18 | (uVar3 & 0xff0000) >> 8 | (uVar3 & 0xff00) << 8;
  }
  protocol_send_server(1,0,0,0,0x27,pvVar2,0x10);
  return;
}


