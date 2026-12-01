/* 004084b4 FUN_004084b4 */

void FUN_004084b4(void)

{
  pthread_t *ppVar1;
  undefined *puVar2;
  undefined *puVar3;
  int iVar4;
  pthread_t pVar5;
  
  puVar2 = PTR_DAT_0040857c;
  FUN_004081f0();
  pVar5 = *(pthread_t *)puVar2;
  if ((pVar5 == 0) || (iVar4 = pthread_cancel(pVar5), iVar4 == 0)) {
    puVar3 = PTR_DAT_00408580;
    if ((*(pthread_t *)PTR_DAT_00408580 == 0) ||
       (iVar4 = pthread_cancel(*(pthread_t *)PTR_DAT_00408580), iVar4 == 0)) {
      pVar5 = *(pthread_t *)puVar2;
      if (pVar5 == 0) {
        pVar5 = *(pthread_t *)puVar3;
      }
      else {
        iVar4 = pthread_join(pVar5,(void **)0x0);
        if (iVar4 != 0) {
          puts(PTR_s_pthread_join_bootloader_com_port_004085a0);
          goto LAB_004084d0;
        }
        pVar5 = *(pthread_t *)puVar3;
        *(undefined4 *)PTR_DAT_0040857c = 0;
      }
      if (pVar5 != 0) {
        iVar4 = pthread_join(pVar5,(void **)0x0);
        ppVar1 = (pthread_t *)PTR_DAT_00408584;
        if (iVar4 == 0) {
          pVar5 = *(pthread_t *)PTR_DAT_00408584;
          *(undefined4 *)PTR_DAT_00408580 = 0;
          goto joined_r0x00408528;
        }
        puts(PTR_s_pthread_join_bootloader_runapp_t_0040859c);
      }
    }
    else {
      puts(PTR_s_pthread_cancel_bootloader_runapp_00408590);
    }
  }
  else {
    puts(PTR_s_pthread_cancel_bootloader_com_po_00408594);
  }
LAB_004084d0:
  pVar5 = *(pthread_t *)PTR_DAT_00408584;
  ppVar1 = (pthread_t *)PTR_DAT_00408584;
joined_r0x00408528:
  if (pVar5 != 0) {
    iVar4 = pthread_cancel(pVar5);
    if (iVar4 == 0) {
      if (*ppVar1 != 0) {
        iVar4 = pthread_join(*ppVar1,(void **)0x0);
        if (iVar4 == 0) {
          *ppVar1 = 0;
        }
        else {
          puts(PTR_s_pthread_join_rmdeamon_unpack_thr_00408598);
        }
      }
    }
    else {
      puts(PTR_s_pthread_cancel_rmdeamon_unpack_t_004085a4);
    }
  }
  FUN_00406fbc();
  FUN_00407c8c();
  sem_destroy((sem_t *)PTR_DAT_00408588);
  puts(PTR_s_AllCleanup__0040858c);
  return;
}


