/* 004081f0 FUN_004081f0 */

undefined4 FUN_004081f0(void)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined4 uVar3;
  int iVar4;
  pthread_t __th;
  
  puVar1 = PTR_DAT_00408274;
  if ((*(pthread_t *)PTR_DAT_00408274 == 0) ||
     (iVar4 = pthread_cancel(*(pthread_t *)PTR_DAT_00408274), iVar4 == 0)) {
    puVar2 = PTR_DAT_00408278;
    if ((*(pthread_t *)PTR_DAT_00408278 == 0) ||
       (iVar4 = pthread_cancel(*(pthread_t *)PTR_DAT_00408278), iVar4 == 0)) {
      if (*(pthread_t *)puVar1 == 0) {
        __th = *(pthread_t *)puVar2;
      }
      else {
        iVar4 = pthread_join(*(pthread_t *)puVar1,(void **)0x0);
        if (iVar4 != 0) {
          puts(PTR_s_pthread_join_monitor_ipc_thread_f_00408288);
          return 0xffffffff;
        }
        __th = *(pthread_t *)puVar2;
        *(undefined4 *)PTR_DAT_00408274 = 0;
      }
      if (__th == 0) {
        uVar3 = 0;
      }
      else {
        iVar4 = pthread_join(__th,(void **)0x0);
        if (iVar4 == 0) {
          *(undefined4 *)PTR_DAT_00408278 = 0;
          return 0;
        }
        puts(PTR_s_pthread_join_monitor_checkapp_th_00408284);
        uVar3 = 0xffffffff;
      }
    }
    else {
      puts(PTR_s_pthread_cancel_monitor_checkapp__0040827c);
      uVar3 = 0xffffffff;
    }
  }
  else {
    puts(PTR_s_pthread_cancel_monitor_ipc_threa_00408280);
    uVar3 = 0xffffffff;
  }
  return uVar3;
}


