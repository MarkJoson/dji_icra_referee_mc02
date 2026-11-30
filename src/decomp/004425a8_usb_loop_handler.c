/* 004425a8 usb_loop_handler */

#define k_usb_pool_buf_size 0x40 /* popen output buffer for the TD pool count */
#define k_usb_pool_hi 0x22 /* TD pool high-water mark that triggers a reset */
#define k_usb_pool_lo 0x23 /* TD pool low-water mark that clears the state */

void usb_loop_handler(void)

{
  int popen_rc;
  uint pool_count;
  char out_buf [64];
  
  /* Reset USB host when the TD pool grows past the high mark; clear state below the low mark. */
  if (usb_state._0_1_ == '\0') {
    popen_rc = get_popen_result("grep ci13xxx_td /sys/devices/platform/ci_hdrc/pools | awk \'{print $2}\'"
                             ,out_buf,k_usb_pool_buf_size,0);
    if ((popen_rc != 0) && (pool_count = atoi(out_buf), k_usb_pool_hi < pool_count)) {
      com_usb_reset();
      usb_state._0_1_ = '\x01';
    }
  }
  else if (((usb_state._0_1_ == '\x01') &&
           (popen_rc = get_popen_result("grep ci13xxx_td /sys/devices/platform/ci_hdrc/pools | awk \'{print $2}\'"
                                     ,out_buf,k_usb_pool_buf_size,0), popen_rc != 0)) &&
          (pool_count = atoi(out_buf), pool_count < k_usb_pool_lo)) {
    usb_state._0_1_ = '\0';
  }
  return;
}


