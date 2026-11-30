/* 00429a90 rcv_unpack_thread */

void rcv_unpack_thread(void)

{
  int iVar1;
  
  do {
    iVar1 = get_forword_mode();
    if (iVar1 == 0) {
      com_rcv();
      protocol_user_unpack(0);
    }
    else {
      com_forword();
    }
    sleepms(1);
  } while( true );
}


