/* 00439e98 wifi_throughput_test */

uint wifi_throughput_test(char *param_1)

{
  int iVar1;
  uint uVar2;
  char acStack_108 [128];
  char acStack_88 [132];
  
  if (param_1 == (char *)0x0) {
    return 0;
  }
  sprintf(acStack_108,"iperf -c %s -t 1|grep Mbits|awk \'{print $8}\'",param_1);
  memset(acStack_88,0,0x80);
  iVar1 = get_popen_result(acStack_108,acStack_88,0x80,1);
  uVar2 = 0;
  if (0 < iVar1) {
    uVar2 = atoi(acStack_88);
    uVar2 = uVar2 & 0xffff;
  }
  return uVar2;
}


