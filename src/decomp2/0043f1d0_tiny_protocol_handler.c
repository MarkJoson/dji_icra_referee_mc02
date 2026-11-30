/* 0043f1d0 tiny_protocol_handler */

void tiny_protocol_handler(int param_1)

{
  if (param_1 == 0) {
    return;
  }
  com_svrsock_write();
  return;
}


