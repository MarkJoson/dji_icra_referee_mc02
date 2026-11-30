/* 0043f1d0 tiny_protocol_handler */
/* Renamed: param_1 -> pack */

void tiny_protocol_handler(int pack)

{
  if (pack == 0) {
    return;
  }
  com_svrsock_write();
  return;
}


