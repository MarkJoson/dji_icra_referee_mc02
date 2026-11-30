/* 0042eef8 atsha204a_set_data_zone_handle */

void atsha204a_set_data_zone_handle(undefined4 param_1,int param_2)

{
  undefined1 uVar1;
  void *pvVar2;
  int iVar3;
  int iVar4;
  undefined1 auStack_38 [24];
  unsigned char __pad16[16]; unsigned char __frame[20];
#define local_20 (*( undefined1 (*)[12] )( __frame + 0 ))
  local_20[0] = 0;
  oled_disable();
  if (*(char *)(param_2 + 0xf) == '\0') {
    pvVar2 = memcpy(&DAT_00489dd0,(void *)(param_2 + 0x10),0x100);
    iVar4 = 0;
    iVar3 = 0;
    uVar1 = local_20[0];
    do {
      local_20[0] = uVar1;
      iVar3 = atsha204a_write_slot(iVar4,(int)pvVar2 + iVar3);
      local_20[0] = (undefined1)iVar3;
      if (iVar3 != 0) break;
      iVar4 = iVar4 + 1;
      iVar3 = iVar4 * 0x20;
      uVar1 = 0;
    } while (iVar4 != 8);
  }
  else if (*(char *)(param_2 + 0xf) == '\x01') {
    iVar4 = 8;
    memcpy(&DAT_00489ed0,(void *)(param_2 + 0x10),0x100);
    iVar3 = 0x100;
    uVar1 = local_20[0];
    do {
      local_20[0] = uVar1;
      iVar3 = atsha204a_write_slot(iVar4,&DAT_00489dd0 + iVar3);
      local_20[0] = (undefined1)iVar3;
      if (iVar3 != 0) break;
      iVar4 = iVar4 + 1;
      iVar3 = iVar4 * 0x20;
      uVar1 = 0;
    } while (iVar4 != 0x10);
  }
  oled_enable();
  protocol_sendcfg_receiver
            (auStack_38,*(undefined1 *)(param_2 + 8),*(byte *)(param_2 + 9) >> 5,
             *(byte *)(param_2 + 9) & 0x1f);
  protocol_send_v0(auStack_38,0x140b,local_20,1);
  return;
}


