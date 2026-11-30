/* 0042ed44 atsha204a_get_data_zone_handle */

void atsha204a_get_data_zone_handle(undefined4 param_1,int param_2)

{
  char cVar1;
  undefined *__src;
  int iVar2;
  int iVar3;
  int iVar4;
  unsigned char __pad16[16]; unsigned char __frame[5146];
#define local_140 (*( char * )( __frame + 0 ))
  undefined1 auStack_13f [259];
  undefined1 auStack_3c [32];
  
  cVar1 = *(char *)(param_2 + 0xf);
  local_140 = cVar1;
  oled_disable();
  if (cVar1 == '\0') {
    iVar4 = 0;
    do {
      iVar2 = iVar4 + 1;
      FUN_0042e9c4(iVar4,&DAT_00491fe0 + iVar4 * 0x20,0,&DAT_00489db0);
      iVar4 = iVar2;
    } while (iVar2 != 4);
    iVar2 = 0x80;
    iVar4 = 4;
    do {
      iVar3 = iVar4 + 1;
      FUN_0042e9c4(iVar4,&DAT_00491fe0 + iVar2,4,&DAT_00489d90);
      iVar2 = iVar3 * 0x20;
      iVar4 = iVar3;
    } while (iVar3 != 8);
  }
  else if (cVar1 == '\x01') {
    iVar4 = 8;
    do {
      iVar2 = iVar4 + 1;
      FUN_0042e9c4(iVar4,&DAT_00491fe0 + iVar4 * 0x20,8,&DAT_00489d70);
      iVar4 = iVar2;
    } while (iVar2 != 0xc);
    iVar2 = 0x180;
    iVar4 = 0xc;
    do {
      iVar3 = iVar4 + 1;
      FUN_0042e9c4(iVar4,&DAT_00491fe0 + iVar2,0xc,&DAT_00489d50);
      iVar2 = iVar3 * 0x20;
      iVar4 = iVar3;
    } while (iVar3 != 0x10);
  }
  oled_enable();
  if (local_140 == '\0') {
    __src = &DAT_00491fe0;
  }
  else {
    if (local_140 != '\x01') goto LAB_0042eea8;
    __src = &DAT_004920e0;
  }
  memcpy(auStack_13f,__src,0x100);
LAB_0042eea8:
  protocol_sendcfg_receiver
            (auStack_3c,*(undefined1 *)(param_2 + 8),*(byte *)(param_2 + 9) >> 5,
             *(byte *)(param_2 + 9) & 0x1f);
  protocol_send_v0(auStack_3c,0x140a,&local_140,0x101);
  return;
}


