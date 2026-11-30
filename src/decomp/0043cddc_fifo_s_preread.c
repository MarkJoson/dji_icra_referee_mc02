/* 0043cddc fifo_s_preread */

int fifo_s_preread(int_u *param_1,int param_2)

{
  int iVar1;
  char *pcVar2;
  
  if (param_1 == (int_u *)0x0) {
    printf("[assert]: %s, %d",
           "/var/lib/jenkins/workspace/FQ1702-DB-MC-Linux/src/protocol_v1/robomaster_protocol/support/fifo.c"
           ,0x1e2);
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  iVar1 = 0;
  if (param_2 <= param_1[3]) {
    pcVar2 = (char *)(param_1[4] + param_2);
    if ((char *)param_1[1] < pcVar2) {
      pcVar2 = pcVar2 + *param_1 + (-1 - param_1[1]);
    }
    iVar1 = (int)*pcVar2;
  }
  return iVar1;
}


