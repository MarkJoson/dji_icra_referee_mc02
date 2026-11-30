extern void dbgv(const char*,unsigned);
/* 00411ee0 main */

undefined4 main(int param_1,int param_2)

{ unsigned exp_ra;
  int iVar1;
  undefined **ppuVar2;
  code *pcVar3;
  
  { __asm__ volatile("move %0,$31":"=r"(exp_ra)); }
  dbgv("main@start",(unsigned)DAT_01893604);
  system("date -s \"1971-01-01 01:01\""); { unsigned r; __asm__ volatile("lw %0,84($30)":"=r"(r)); if(r!=exp_ra) dbgv("mn_date",r); }
  wifi_info_init(); { unsigned r; __asm__ volatile("lw %0,84($30)":"=r"(r)); if(r!=exp_ra) dbgv("mn_wifi",r); }
  module_state_errno_init(); { unsigned r; __asm__ volatile("lw %0,84($30)":"=r"(r)); if(r!=exp_ra) dbgv("mn_mse",r); }
  main_argc = param_1;
  main_argv = heap_malloc(param_1 << 2); { unsigned r; __asm__ volatile("lw %0,84($30)":"=r"(r)); if(r!=exp_ra) dbgv("mn_hmal",r); }
  for (iVar1 = 0; iVar1 < param_1; iVar1 = iVar1 + 1) {
    *(undefined4 *)(main_argv + iVar1 * 4) = *(undefined4 *)(param_2 + iVar1 * 4);
  }
  param_init(0,0,0); { unsigned r; __asm__ volatile("lw %0,84($30)":"=r"(r)); if(r!=exp_ra) dbgv("mn_param",r); }
  sysparam_init(); { unsigned r; __asm__ volatile("lw %0,84($30)":"=r"(r)); if(r!=exp_ra) dbgv("mn_sysp",r); }
  robot_vtm_tab_init(); { unsigned r; __asm__ volatile("lw %0,84($30)":"=r"(r)); if(r!=exp_ra) dbgv("mn_vtm",r); }
  ppuVar2 = &PTR_thread_protocol_init_0044619c;
  dbgv("pcreate",(unsigned)(FUN_00412200)), pthread_create(&DAT_0048a824,(pthread_attr_t *)0x0,FUN_00412200,(void *)0x0);
  dbgv("pcreate",(unsigned)(FUN_004121a0)), pthread_create((pthread_t *)&DAT_0048a820,(pthread_attr_t *)0x0,FUN_004121a0,(void *)0x0);
  dbgv("main@tbl",(unsigned)DAT_01893604); { unsigned r; __asm__ volatile("lw %0,84($30)":"=r"(r)); if(r!=exp_ra) dbgv("mn_tbl",r); }
  do {
    pcVar3 = (code *)*ppuVar2;
    ppuVar2 = ppuVar2 + 1;
    (*pcVar3)();
  } while (ppuVar2 != (undefined **)((uchar_u *)&__gold_rodata + 0x40));
  pthread_join(DAT_0048a824,(void **)0x0);
  dbgv("main_end",0);
  return 0;
}


