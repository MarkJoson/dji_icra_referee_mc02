/* 0042f65c camera_loop_handle */

void camera_loop_handle(void)

{
  uint uVar1;
  int iVar2;
  char cVar3;
  undefined1 auStack_28 [28];
  
  switch(DAT_004921e8 + -1) {
  case '\0':
    DAT_0048a034 = -1;
    DAT_0048a038 = 0xff;
    DAT_004921ec = '\0';
    DAT_004921ed = '\0';
    protocol_sendcfg_receiver(auStack_28,6,0,0);
    protocol_sendcfg_attr(auStack_28,2,500,1,0);
    protocol_sendcfg_version(auStack_28,1);
    protocol_send(auStack_28,0x1303,0,0);
    DAT_004921e4 = get_systemtime_ms(1);
    cVar3 = '\x02';
    break;
  case '\x01':
    cVar3 = '\x03';
    if (DAT_0048a034 != 1) {
      uVar1 = get_systemtime_ms(1);
      if (uVar1 <= DAT_004921e4 + 2000U) {
        return;
      }
      DAT_0048a034 = 0;
      iVar2 = sysparam_get_fun_en(1);
      if (iVar2 == 0) {
        cVar3 = '\x05';
      }
      else {
        cVar3 = '\x03';
      }
    }
    break;
  case '\x02':
    iVar2 = FUN_0042f4e4();
    cVar3 = '\x01';
    if (iVar2 != -1) {
      iVar2 = get_systemtime_ms(1);
      DAT_004921e0 = iVar2 + 1000;
      goto LAB_0042f8d4;
    }
    break;
  case '\x03':
    uVar1 = get_systemtime_ms(1);
    if (uVar1 <= DAT_004921e0 + 1000U) {
      return;
    }
    DAT_004921e0 = get_systemtime_ms(1);
    protocol_sendcfg_receiver(auStack_28,6,0,0);
    if (DAT_0048a034 == 0) {
      protocol_send_v0(auStack_28,0x1301,0,0);
      iVar2 = 0;
    }
    else if (DAT_0048a034 == 1) {
      protocol_sendcfg_attr(auStack_28,2,500,1,0);
      protocol_sendcfg_version(auStack_28,1);
      protocol_send(auStack_28,0x1305,&DAT_004921ed,1);
      iVar2 = 1;
    }
    else {
      iVar2 = -1;
    }
    if (iVar2 == -1) {
      DAT_004921e8 = '\x01';
    }
    if (DAT_004921ec == DAT_004921ed) {
      return;
    }
    iVar2 = FUN_0042f4e4();
    if (iVar2 == -1) {
      DAT_004921e8 = 1;
      return;
    }
    return;
  case '\x04':
    iVar2 = sysparam_get_fun_en(1);
    if (iVar2 == 0) {
      return;
    }
LAB_0042f8d4:
    cVar3 = '\x04';
    break;
  default:
    goto switchD_0042f69c_default;
  }
  DAT_004921e8 = cVar3;
switchD_0042f69c_default:
  return;
}


