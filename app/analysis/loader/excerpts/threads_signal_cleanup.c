===== 0x40828c FUN_0040828c

void FUN_0040828c(void)

{
  undefined4 *puVar1;
  int iVar2;
  undefined1 auStack_410 [1024];
  int aiStack_10 [2];
  
  iVar2 = pthread_setcancelstate(0,aiStack_10);
  if (iVar2 != 0) {
    puts(PTR_s_monitor_ipc_thread_pthread_setca_004082ec);
  }
  iVar2 = pthread_setcanceltype(1,aiStack_10);
  puVar1 = (undefined4 *)PTR_DAT_004082e4;
  if (iVar2 != 0) {
    puts(PTR_s_monitor_ipc_thread_pthread_setca_004082e8);
    puVar1 = (undefined4 *)PTR_DAT_004082e4;
  }
  do {
    iVar2 = FUN_00407df4(auStack_410,0x400);
    if ((0 < iVar2) && ((code *)*puVar1 != (code *)0x0)) {
      (*(code *)*puVar1)(auStack_410,iVar2,2);
    }
    pthread_testcancel();
  } while( true );
}


===== 0x4082f0 FUN_004082f0

void FUN_004082f0(void)

{
  int *piVar1;
  int *piVar2;
  int iVar3;
  int aiStack_18 [3];
  
  iVar3 = pthread_setcancelstate(0,aiStack_18);
  if (iVar3 != 0) {
    puts(PTR_s_monitor_checkapp_thread_pthread__00408384);
  }
  iVar3 = pthread_setcanceltype(1,aiStack_18);
  piVar1 = (int *)PTR_DAT_0040836c;
  piVar2 = (int *)PTR_DAT_00408368;
  if (iVar3 != 0) {
    puts(PTR_s_monitor_checkapp_thread_pthread__00408380);
    piVar1 = (int *)PTR_DAT_0040836c;
    piVar2 = (int *)PTR_DAT_00408368;
  }
  do {
    if ((*piVar2 == 0) && (*piVar1 == 1)) {
      iVar3 = FUN_00407828(PTR_s_wifiapp_00408374);
      if (((iVar3 != 0) && (*(int *)PTR_DAT_00408368 == 0)) && (*(int *)PTR_DAT_0040836c == 1)) {
        system(PTR_s_wifiapp___00408378);
        puts(PTR_s_wifiapp_did_not_execute_0040837c);
      }
    }
    else {
      puts(PTR_s____wifiapp_can_t_be_executed_00408370);
    }
    pthread_testcancel();
    sleep(1);
  } while( true );
}


===== 0x408388 FUN_00408388

void FUN_00408388(void)

{
  int iVar1;
  int aiStack_10 [3];
  
  iVar1 = pthread_setcancelstate(0,aiStack_10);
  if (iVar1 == 0) {
    iVar1 = pthread_setcanceltype(1,aiStack_10);
  }
  else {
    puts(PTR_s_bootloader_com_port_thread_pthre_004083c8);
    iVar1 = pthread_setcanceltype(1,aiStack_10);
  }
  if (iVar1 != 0) {
    puts(PTR_s_bootloader_com_port_thread_pthre_004083cc);
  }
  do {
    FUN_00406fdc();
    pthread_testcancel();
  } while( true );
}


===== 0x4083d0 FUN_004083d0

void FUN_004083d0(void)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined *__sem;
  int iVar3;
  int aiStack_18 [3];
  
  iVar3 = pthread_setcancelstate(0,aiStack_18);
  if (iVar3 != 0) {
    puts(PTR_s_bootloader_runapp_thread_pthread_00408464);
  }
  iVar3 = pthread_setcanceltype(1,aiStack_18);
  if (iVar3 != 0) {
    puts(PTR_s_bootloader_runapp_thread_pthread_00408460);
  }
  usleep(50000);
  puVar2 = PTR_DAT_00408450;
  puVar1 = PTR_DAT_0040844c;
  do {
    if (*(int *)puVar1 == 1) {
      iVar3 = FUN_00407930();
      __sem = PTR_DAT_0040845c;
      if (iVar3 == 0) {
        if (*(int *)PTR_DAT_0040844c == 1) {
          *(undefined4 *)puVar2 = 0;
          sem_post((sem_t *)__sem);
        }
        else {
          puts(PTR_s____update_state_had_changed_2__00408458);
        }
      }
    }
    else {
      puts(PTR_s____update_state_had_changed_1__00408454);
    }
    pthread_testcancel();
    sleep(1);
  } while( true );
}


===== 0x408468 FUN_00408468

void FUN_00408468(void)

{
  int iVar1;
  int aiStack_10 [3];
  
  iVar1 = pthread_setcancelstate(0,aiStack_10);
  if (iVar1 == 0) {
    iVar1 = pthread_setcanceltype(1,aiStack_10);
  }
  else {
    puts(PTR_s_rmdeamon_unpack_thread_pthread_s_004084ac);
    iVar1 = pthread_setcanceltype(1,aiStack_10);
  }
  if (iVar1 != 0) {
    puts(PTR_s_rmdeamon_unpack_thread_pthread_s_004084b0);
  }
  do {
    FUN_004016a8();
    usleep(500);
  } while( true );
}


===== 0x4085a8 FUN_004085a8

void FUN_004085a8(int param_1)

{
  if (param_1 - 1U < 3) {
    FUN_004084b4();
                    /* WARNING: Subroutine does not return */
    exit(0);
  }
  return;
}


===== 0x4085b0 FUN_004085b0

void FUN_004085b0(void)

{
  FUN_004084b4();
                    /* WARNING: Subroutine does not return */
  exit(0);
}


===== 0x4085c0 FUN_004085c0

void FUN_004085c0(undefined4 param_1)

{
  *(undefined4 *)PTR_DAT_004085c8 = param_1;
  return;
}


===== 0x4085d8 FUN_004085d8

void FUN_004085d8(undefined4 param_1)

{
  *(undefined4 *)PTR_DAT_004085e0 = param_1;
  return;
}


===== 0x4085e4 FUN_004085e4

undefined4 FUN_004085e4(void)

{
  return *(undefined4 *)PTR_DAT_004085ec;
}


INFO  REPORT: Save succeeded for processed file: /rm_deamon (HeadlessAnalyzer)  
