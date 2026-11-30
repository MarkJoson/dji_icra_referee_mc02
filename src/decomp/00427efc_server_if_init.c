/* 00427efc server_if_init */

undefined4 server_if_init(void)

{
  /* wave 2: init_ret is the function result (0/-1). */
  undefined4 init_ret;
  
  g_com_server_if_fd = g_com_svrsock_fd;
  g_com_server_if_timer = stimer_creat("server_if",0x5dc,0,0,server_if_timer_cb);
  if (g_com_server_if_timer == 0) {
    init_ret = 0xffffffff;
  }
  else {
    stimer_stop(g_com_server_if_timer);
    init_ret = 0;
  }
  return init_ret;
}


