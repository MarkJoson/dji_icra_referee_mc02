/* 0042ec0c atsha204a_get_config_zone_handle */

void atsha204a_get_config_zone_handle(undefined4 param_1,int param_2)

{
  int iVar1;
  undefined1 auStack_80 [20];
  undefined1 auStack_6c [68];
  undefined1 auStack_28 [28];
  
  oled_disable();
  iVar1 = atcab_read_config_zone(auStack_80);
  oled_enable();
  printf("cmd %x: get_config zone. status:%d\r\n",0x1408,-(uint)(iVar1 != 0));
  if (-(uint)(iVar1 != 0) == 0) {
    protocol_sendcfg_receiver
              (auStack_28,*(undefined1 *)(param_2 + 8),*(byte *)(param_2 + 9) >> 5,
               *(byte *)(param_2 + 9) & 0x1f);
    protocol_send_v0(auStack_28,0x1408,auStack_6c,0x20);
  }
  return;
}


