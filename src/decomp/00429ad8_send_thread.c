/* 00429ad8 send_thread */

void send_thread(void)

{
  int mode;
  
  do {
    mode = get_forword_mode();
    if (mode == 0) {
      protocol_user_flush_sendlist();
    }
    sleepms(1);
  } while( true );
}


