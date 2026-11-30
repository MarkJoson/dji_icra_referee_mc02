/* LAB_004121a0 */

void module_state_poll_thread(void)

{
  short sVar1;
  undefined1 auStack_28 [24];
  undefined1 auStack_10 [8];
  
  sVar1 = 2;
  do {
    if (sVar1 == 0) {
      auStack_10[0] = 0;
      sVar1 = 2;
      protocol_sendcfg_receiver(auStack_28,0xff,7,0x1f);
      protocol_send_v0(auStack_28,0x1500,auStack_10,1);
    }
    else {
      sVar1 = sVar1 + -1;
    }
    sleepms(100);
  } while( true );
}


