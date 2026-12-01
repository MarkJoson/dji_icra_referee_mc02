/* 000103cc cleanup_module */

void cleanup_module(void)

{
  usb_composite_unregister(&PTR_s_g_serial_00010790);
  return;
}


