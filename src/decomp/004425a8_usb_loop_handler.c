/* 004425a8 usb_loop_handler */

void usb_loop_handler(void)

{
  int iVar1;
  uint uVar2;
  char acStack_48 [64];
  
  if (usb_state._0_1_ == '\0') {
    iVar1 = get_popen_result("grep ci13xxx_td /sys/devices/platform/ci_hdrc/pools | awk \'{print $2}\'"
                             ,acStack_48,0x40,0);
    if ((iVar1 != 0) && (uVar2 = atoi(acStack_48), 0x22 < uVar2)) {
      com_usb_reset();
      usb_state._0_1_ = '\x01';
    }
  }
  else if (((usb_state._0_1_ == '\x01') &&
           (iVar1 = get_popen_result("grep ci13xxx_td /sys/devices/platform/ci_hdrc/pools | awk \'{print $2}\'"
                                     ,acStack_48,0x40,0), iVar1 != 0)) &&
          (uVar2 = atoi(acStack_48), uVar2 < 0x23)) {
    usb_state._0_1_ = '\0';
  }
  return;
}


