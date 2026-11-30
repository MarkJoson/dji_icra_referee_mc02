/* 00444d70 req_enter_exit_autotest_mode */

void req_enter_exit_autotest_mode(undefined4 param_1,int param_2)

{
  char *pcVar1;
  unsigned char __pad16[16]; unsigned char __frame[252];
#define local_90 (*( undefined1 * )( __frame + 0 ))
#define local_8f (*( undefined4 * )( __frame + 1 ))

  undefined1 auStack_8b [103];
  undefined1 auStack_24 [28];
  
  local_90 = 0;
  local_8f = 3;
  memcpy(auStack_8b,"RM_MC_AUTOTEST_",0xf);
  if (*(char *)(param_2 + 0xf) == '\0') {
    if (DAT_0189798c == 0) {
      local_90 = 2;
    }
    else {
      DAT_0189798c = 0;
    }
  }
  else if (DAT_0189798c == 0) {
    DAT_0189798c = 1;
    DAT_0048a5b0._0_1_ = *(undefined1 *)(param_2 + 8);
    DAT_0048a5b0._1_1_ = *(undefined1 *)(param_2 + 9);
    pcVar1 = &DAT_0189799c;
    do {
      if (*pcVar1 == '\x01') {
        pcVar1[1] = *(char *)(*(int_u *)(pcVar1 + -8) + 0x18);
      }
      pcVar1 = pcVar1 + 0x10;
    } while (pcVar1 != (char *)0x1897b7c);
  }
  else {
    local_90 = 1;
  }
  protocol_sendcfg_receiver
            (auStack_24,*(undefined1 *)(param_2 + 8),*(byte *)(param_2 + 9) >> 5,
             *(byte *)(param_2 + 9) & 0x1f);
  protocol_send_v0(auStack_24,0xec,&local_90,0x14);
  return;
}


