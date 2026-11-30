/* 004282f4 com_svrsock_rmtool_init */

void com_svrsock_rmtool_init(void)

{
  g_com_rmtool_fd = svrsock_init_rmtool();
  return;
}


