/* 004296f0 svrsock_rmtool_deinit */

void svrsock_rmtool_deinit(void)

{
  if (-1 < DAT_004898b4) {
    close(DAT_004898b4);
    DAT_004898b4 = -1;
  }
  return;
}


