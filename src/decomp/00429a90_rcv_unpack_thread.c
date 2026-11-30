/* 00429a90 rcv_unpack_thread */

void rcv_unpack_thread(void)

{
  int mode;
  
  do {
    mode = get_forword_mode();
    if (mode == 0) {
      com_rcv();
      protocol_user_unpack(0);
    }
    else {
      com_forword();
    }
    sleepms(1);
  } while( true );
}


