/* 004085f0 FUN_004085f0 */

undefined4 FUN_004085f0(void)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined *puVar3;
  int iVar4;
  pthread_attr_t pStack_58;
  pthread_t *local_30;
  
  signal(1,(__sighandler_t)PTR_LAB_004085a8_1_00408874);
  signal(2,(__sighandler_t)PTR_LAB_004085a8_1_00408874);
  signal(3,(__sighandler_t)PTR_LAB_004085a8_1_00408874);
  iVar4 = sem_init((sem_t *)PTR_DAT_00408878,0,1);
  if ((char)iVar4 == -1) {
    perror(PTR_s_semaphore_intitialization_failed_004088ec);
                    /* WARNING: Subroutine does not return */
    exit(1);
  }
  FUN_00407a38();
  FUN_00406f00();
  iVar4 = FUN_00407ce4();
  if (iVar4 != 0) {
    puts(PTR_s_wifiMsgInit_fail_004088e8);
    return 0xffffffff;
  }
  pthread_attr_init(&pStack_58);
  pthread_attr_setstacksize(&pStack_58,DAT_0040887c);
  pthread_attr_setdetachstate(&pStack_58,0);
  if ((*(int *)PTR_DAT_00408880 == 0) &&
     (iVar4 = pthread_create((pthread_t *)PTR_DAT_00408880,&pStack_58,
                             (__start_routine *)PTR_LAB_00408468_1_004088f0,(void *)0x0), iVar4 != 0
     )) {
    puts(PTR_s_create_rmdeamon_unpack_thread_fa_004088f4);
  }
  pthread_attr_init(&pStack_58);
  pthread_attr_setdetachstate(&pStack_58,0);
  if ((*(int *)PTR_DAT_00408884 == 0) &&
     (iVar4 = pthread_create((pthread_t *)PTR_DAT_00408884,&pStack_58,
                             (__start_routine *)PTR_LAB_00408388_1_004088c0,(void *)0x0), iVar4 != 0
     )) {
    puts(PTR_s_create_bootloader_com_port_threa_004088c4);
    local_30 = (pthread_t *)PTR_DAT_00408888;
  }
  else {
    local_30 = (pthread_t *)PTR_DAT_00408888;
    if ((*(int *)PTR_DAT_00408888 == 0) &&
       (iVar4 = pthread_create((pthread_t *)PTR_DAT_00408888,&pStack_58,
                               (__start_routine *)PTR_LAB_004083d0_1_004088b8,(void *)0x0),
       iVar4 != 0)) {
      puts(PTR_s_create_bootloader_runapp_thread_f_004088bc);
    }
  }
  puVar3 = PTR_DAT_00408894;
  puVar2 = PTR_DAT_00408890;
  puts(PTR_s_bootloader_create_ok_0040888c);
LAB_0040867c:
  do {
    sem_wait((sem_t *)PTR_DAT_00408878);
    iVar4 = *(int *)puVar2;
    while (iVar4 == 0) {
      if (*(int *)puVar3 == 0) goto LAB_0040867c;
      puts(PTR_s_bootloader_destory_begin_00408898);
      if ((*(pthread_t *)PTR_DAT_00408884 == 0) ||
         (iVar4 = pthread_cancel(*(pthread_t *)PTR_DAT_00408884), iVar4 == 0)) {
        if ((*local_30 == 0) || (iVar4 = pthread_cancel(*local_30), iVar4 == 0)) {
          if (*(pthread_t *)PTR_DAT_00408884 != 0) {
            iVar4 = pthread_join(*(pthread_t *)PTR_DAT_00408884,(void **)0x0);
            if (iVar4 != 0) {
              puts(PTR_s_pthread_join_bootloader_com_port_004088e4);
              goto LAB_004086b2;
            }
            *(undefined4 *)PTR_DAT_00408884 = 0;
          }
          if (*local_30 != 0) {
            iVar4 = pthread_join(*local_30,(void **)0x0);
            if (iVar4 == 0) {
              *(undefined4 *)PTR_DAT_00408888 = 0;
            }
            else {
              puts(PTR_s_pthread_join_bootloader_runapp_t_004088e0);
            }
          }
        }
        else {
          puts(PTR_s_pthread_cancel_bootloader_runapp_004088dc);
        }
      }
      else {
        puts(PTR_s_pthread_cancel_bootloader_com_po_004088d8);
      }
LAB_004086b2:
      FUN_00406fbc();
      puts(PTR_s_bootloader_destory_ok_0040889c);
      pthread_attr_init(&pStack_58);
      pthread_attr_setdetachstate(&pStack_58,0);
      if ((*(int *)PTR_DAT_004088a0 == 0) &&
         (iVar4 = pthread_create((pthread_t *)PTR_DAT_004088a0,&pStack_58,
                                 (__start_routine *)PTR_LAB_0040828c_1_004088d0,(void *)0x0),
         iVar4 != 0)) {
        puts(PTR_s_create_monitor_ipc_thread_failed_004088d4);
      }
      else if ((*(int *)PTR_DAT_004088a4 == 0) &&
              (iVar4 = pthread_create((pthread_t *)PTR_DAT_004088a4,&pStack_58,
                                      (__start_routine *)PTR_LAB_004082f0_1_004088c8,(void *)0x0),
              iVar4 != 0)) {
        puts(PTR_s_create_monitor_checkapp_thread_f_004088cc);
      }
      puVar1 = PTR_s_mointor_create_ok_004088a8;
      *(undefined4 *)puVar3 = 0;
      *(undefined4 *)puVar2 = 0;
      puts(puVar1);
      sem_wait((sem_t *)PTR_DAT_00408878);
      iVar4 = *(int *)puVar2;
    }
    if ((iVar4 == 1) && (*(int *)puVar3 != 1)) {
      puts(PTR_s_mointor_destory_begin_004088ac);
      *(undefined4 *)PTR_DAT_00408890 = 1;
      FUN_004081f0();
      puts(PTR_s_mointor_destory_ok_004088b0);
      system(PTR_s_killall__q_wifiapp_004088b4);
      FUN_00406f00();
      pthread_attr_init(&pStack_58);
      pthread_attr_setdetachstate(&pStack_58,0);
      if ((*(int *)PTR_DAT_00408884 == 0) &&
         (iVar4 = pthread_create((pthread_t *)PTR_DAT_00408884,&pStack_58,
                                 (__start_routine *)PTR_LAB_00408388_1_004088c0,(void *)0x0),
         iVar4 != 0)) {
        puts(PTR_s_create_bootloader_com_port_threa_004088c4);
      }
      else if ((*local_30 == 0) &&
              (iVar4 = pthread_create((pthread_t *)PTR_DAT_00408888,&pStack_58,
                                      (__start_routine *)PTR_LAB_004083d0_1_004088b8,(void *)0x0),
              iVar4 != 0)) {
        puts(PTR_s_create_bootloader_runapp_thread_f_004088bc);
      }
      puVar1 = PTR_s_bootloader_create_ok_0040888c;
      *(undefined4 *)puVar3 = 1;
      *(undefined4 *)puVar2 = 1;
      puts(puVar1);
    }
  } while( true );
}


