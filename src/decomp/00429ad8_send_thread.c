/* 00429ad8 send_thread */

void send_thread(void)

{
  int iVar1;
  
  do {
    iVar1 = get_forword_mode();
    if (iVar1 == 0) {
      protocol_user_flush_sendlist();
    }
    sleepms(1);
  } while( true );
}


