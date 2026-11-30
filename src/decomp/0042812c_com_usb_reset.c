/* 0042812c com_usb_reset */

void com_usb_reset(void)

{
  g_com_usb_reset_pending = 1;
  return;
}


