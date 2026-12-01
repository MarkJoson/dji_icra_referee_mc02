/* 000102f4 init_module */

void init_module(void)

{
  if (DAT_00010738 == '\0') {
    if (DAT_00010988 == '\0') {
      DAT_000106c0 = "Generic Serial config";
      DAT_000106d4 = 1;
      DAT_00010740 = 0xff;
      DAT_00010746 = 0xa6a4;
    }
    else {
      DAT_000106c0 = "CDC OBEX config";
      DAT_000106d4 = 3;
      DAT_00010740 = 2;
      DAT_00010746 = 0xa9a4;
    }
  }
  else {
    DAT_000106c0 = "CDC ACM config";
    DAT_000106d4 = 2;
    DAT_00010740 = 2;
    DAT_00010746 = 0xa7a4;
  }
  DAT_0001077c = DAT_000106c0;
  if (DAT_00010984 != 0) {
    DAT_00010744 = (ushort)((DAT_00010984 & 0xff) << 8) | (ushort)(DAT_00010984 >> 8) & 0xff;
  }
  if (DAT_00010980 != 0) {
    DAT_00010746 = (ushort)((DAT_00010980 & 0xff) << 8) | (ushort)(DAT_00010980 >> 8) & 0xff;
  }
  usb_composite_probe(&PTR_s_g_serial_00010790);
  return;
}


