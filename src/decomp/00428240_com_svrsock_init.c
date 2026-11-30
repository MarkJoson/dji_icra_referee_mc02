/* 00428240 com_svrsock_init */

void com_svrsock_init(void)

{
  g_com_svrsock_fd = svrsock_init();
  return;
}


