/* 00428474 com_ipc_init */

void com_ipc_init(void)

{
  g_com_ipc_fd = ipc_init();
  return;
}


