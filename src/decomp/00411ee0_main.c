extern void dbgv(const char*,unsigned);
/* 00411ee0 main */

undefined4 main(int argc,int argv)

{ unsigned entry_ra; /* saved $ra used by the inline stack-check probes */
  int arg_index;
  undefined **pp_thread_init; /* cursor over p_thread_init_table */
  code *pfn_thread_init; /* one entry of the thread init table */
  
  { __asm__ volatile("move %0,$31":"=r"(entry_ra)); }
  dbgv("main@start",(unsigned)p_protocol_pre_route_cb);
  system("date -s \"1971-01-01 01:01\""); { unsigned r; __asm__ volatile("lw %0,84($30)":"=r"(r)); if(r!=entry_ra) dbgv("mn_date",r); }
  wifi_info_init(); { unsigned r; __asm__ volatile("lw %0,84($30)":"=r"(r)); if(r!=entry_ra) dbgv("mn_wifi",r); }
  module_state_errno_init(); { unsigned r; __asm__ volatile("lw %0,84($30)":"=r"(r)); if(r!=entry_ra) dbgv("mn_mse",r); }
  main_argc = argc;
  main_argv = heap_malloc(argc << 2); { unsigned r; __asm__ volatile("lw %0,84($30)":"=r"(r)); if(r!=entry_ra) dbgv("mn_hmal",r); }
  for (arg_index = 0; arg_index < argc; arg_index = arg_index + 1) {
    *(undefined4 *)(main_argv + arg_index * 4) = *(undefined4 *)(argv + arg_index * 4);
  }
  param_init(0,0,0); { unsigned r; __asm__ volatile("lw %0,84($30)":"=r"(r)); if(r!=entry_ra) dbgv("mn_param",r); }
  sysparam_init(); { unsigned r; __asm__ volatile("lw %0,84($30)":"=r"(r)); if(r!=entry_ra) dbgv("mn_sysp",r); }
  robot_vtm_tab_init(); { unsigned r; __asm__ volatile("lw %0,84($30)":"=r"(r)); if(r!=entry_ra) dbgv("mn_vtm",r); }
  pp_thread_init = &p_thread_init_table;
  dbgv("pcreate",(unsigned)(app_main_loop)), pthread_create(&g_wifi_thread_id,(pthread_attr_t *)0x0,app_main_loop,(void *)0x0);
  dbgv("pcreate",(unsigned)(module_state_poll_thread)), pthread_create((pthread_t *)&g_protocol_sendcfg_thread_id,(pthread_attr_t *)0x0,module_state_poll_thread,(void *)0x0);
  dbgv("main@tbl",(unsigned)p_protocol_pre_route_cb); { unsigned r; __asm__ volatile("lw %0,84($30)":"=r"(r)); if(r!=entry_ra) dbgv("mn_tbl",r); }
  do {
    pfn_thread_init = (code *)*pp_thread_init;
    pp_thread_init = pp_thread_init + 1;
    (*pfn_thread_init)();
  } while (pp_thread_init != (undefined **)((uchar_u *)&__gold_rodata + 0x40));
  pthread_join(g_wifi_thread_id,(void **)0x0);
  dbgv("main_end",0);
  return 0;
}


