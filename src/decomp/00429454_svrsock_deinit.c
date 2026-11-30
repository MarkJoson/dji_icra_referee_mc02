/* 00429454 svrsock_deinit */

void svrsock_deinit(void)

{
  if (-1 < DAT_004898b4) {
    close(DAT_004898b4);
    DAT_004898b4 = -1;
  }
  return;
}


