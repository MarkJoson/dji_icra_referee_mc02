/* 0042ec90 atsha204a_set_config_zone_handle */

void atsha204a_set_config_zone_handle(undefined4 param_1,int param_2)

{
  int iVar1;
  char cVar2;
  unsigned char __pad16[16]; unsigned char __frame[40];
#define local_28 (*( char (*)[24] )( __frame + 0 ))
#define local_10 (*( char (*)[8] )( __frame + 24 ))

  local_10[0] = '\x02';
  memcpy(&DAT_00489fe4,(void *)(param_2 + 0xf),0x20);
  oled_disable();
  local_28[0] = '\0';
  iVar1 = atcab_is_locked(0,local_28);
  cVar2 = '\x02';
  if ((iVar1 == 0) && (cVar2 = '\x01', local_28[0] == '\0')) {
    iVar1 = atcab_write_config_zone(&PTR_DAT_00489fd0);
    cVar2 = (iVar1 != 0) << 1;
  }
  local_10[0] = cVar2;
  oled_enable();
  protocol_sendcfg_receiver
            (local_28,*(undefined1 *)(param_2 + 8),*(byte *)(param_2 + 9) >> 5,
             *(byte *)(param_2 + 9) & 0x1f);
  protocol_send_v0(local_28,0x1409,local_10,1);
  return;
}


