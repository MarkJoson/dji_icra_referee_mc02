/* 004303c4 power_mgr_loop */

void power_mgr_loop(void)

{
  undefined1 auStack_28 [24];
  unsigned char __pad16[16]; unsigned char __frame[6162];
#define local_10 (*( char * )( __frame + 0 ))
#define local_f (*( char * )( __frame + 1 ))
#define local_e (*( char * )( __frame + 2 ))

  local_10 = '\0';
  local_f = '\0';
  local_e = '\0';
  if ((DAT_0048a040 == DAT_0048a044) || (DAT_0048a044 == '\0')) {
    if ((DAT_0048a041 == DAT_0048a045) || (DAT_0048a045 == '\0')) {
      if (DAT_0048a042 == PTR_DAT_0048a046._0_1_) {
        return;
      }
      if (PTR_DAT_0048a046._0_1_ == '\0') {
        return;
      }
      local_e = PTR_DAT_0048a046._0_1_;
    }
    else {
      local_f = DAT_0048a045;
    }
  }
  else {
    local_10 = DAT_0048a044;
  }
  protocol_sendcfg_receiver(auStack_28,0xf,0,0);
  protocol_sendcfg_attr(auStack_28,2,500,1,0);
  protocol_sendcfg_version(auStack_28,1);
  protocol_send(auStack_28,0x1802,&local_10,3);
  return;
}


