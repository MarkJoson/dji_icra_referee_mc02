/* 0042ff6c ntp_init */

void ntp_init(in_addr_t param_1,in_addr_t param_2)

{
  if (param_1 == 0) {
    param_1 = inet_addr("192.168.1.2");
  }
  DAT_00492208 = param_1;
  if (param_2 == 0) {
    param_2 = inet_addr("192.168.1.1");
  }
  DAT_00492204 = param_2;
  if (DAT_00492200 == 0) {
    dbgv("pcreate",(unsigned)(FUN_0042fe70)), pthread_create((pthread_t *)&DAT_00492200,(pthread_attr_t *)0x0,FUN_0042fe70,(void *)0x0);
    return;
  }
  return;
}


