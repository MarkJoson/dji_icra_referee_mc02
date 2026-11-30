/* 00441dac event_msg_process */

void event_msg_process(undefined4 *param_1)

{
  int_u *piVar1;
  undefined4 *puVar2;
  pthread_mutex_t *ppVar3;
  code *pcVar4;
  int iVar5;
  undefined1 auStack_20 [12];
  
  do {
    ppVar3 = (pthread_mutex_t *)param_1[4];
    pthread_mutex_lock(ppVar3);
    puVar2 = (undefined4 *)*param_1;
    if (puVar2 == (undefined4 *)0x0) {
      *param_1 = 0;
    }
    else {
      *param_1 = *puVar2;
    }
    pthread_mutex_unlock(ppVar3);
    if (puVar2 == (undefined4 *)0x0) {
      return;
    }
    iVar5 = *(int_u *)(puVar2[1] + 4);
    for (piVar1 = (int_u *)param_1[3]; piVar1 != (int_u *)0x0; piVar1 = (int_u *)*piVar1) {
      if (piVar1[1] == iVar5) {
        pcVar4 = (code *)piVar1[2];
        if (pcVar4 != (code *)0x0) {
          get_systemtime(1,auStack_20);
          (*pcVar4)(iVar5,puVar2 + 5,puVar2[4],puVar2 + 2);
          get_timediff_us(1,auStack_20);
        }
        break;
      }
    }
    ppVar3 = *(pthread_mutex_t **)(puVar2[1] + 0x24);
    pthread_mutex_lock(ppVar3);
    MemPutBlk(puVar2[1] + 0x1c,puVar2);
    pthread_mutex_unlock(ppVar3);
  } while( true );
}


