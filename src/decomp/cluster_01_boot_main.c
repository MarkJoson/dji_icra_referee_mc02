/* Cluster: boot_main
 * STORAGE CONTAINER ONLY - never compiled as a translation unit.
 * Build extracts each UNIT block to build/unit_src/<unit>.c.
 * See src/merge_units.tsv and docs/CLUSTERS.md.
 */
/* ===== UNIT BEGIN 00411734__init BYTES=149 SHA256=71af561f76b6ae23fe428ba674bf7ed1d0f92e9c2973cfa0f80f9c592fa34c65 ===== */
/* 00411734 _init */

int _init(EVP_PKEY_CTX *ctx)

{
  int iVar1;
  
  thunk_FUN_0041209c();
  iVar1 = __do_global_ctors_aux();
  return iVar1;
}



/* ===== UNIT END 00411734__init ===== */
/* ===== UNIT BEGIN 00411ee0_main BYTES=2244 SHA256=1229cfb6d2f81841c2515be27c814642dcb59580d117e1726e55d67e39ab4730 ===== */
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



/* ===== UNIT END 00411ee0_main ===== */
/* ===== UNIT BEGIN 00412000___start BYTES=541 SHA256=7e337a51d2ebec9bdaf0845c7fd5aa9485b7da8d08dd23a827d71013efdbeb76 ===== */
/* 00412000 __start */

void processEntry __start(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  undefined1 auStack_20 [16];
  undefined *local_10;
  unsigned char __pad16[16]; unsigned char __frame[16];
#define local_c (*( undefined4 * )( __frame + 0 ))
  undefined1 *local_8;
  
  local_8 = auStack_20;
  local_10 = p_got_fini;
  local_c = param_1;
  (*(code *)p_got_u_clibc_main)(p_got_main,param_2,&param_3,p_got_init);
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* ===== UNIT END 00412000___start ===== */
/* ===== UNIT BEGIN 00446140__fini BYTES=82 SHA256=360f117ee2ce0fd68784947778274f84813bdb08472e422364f5af748d3a8dc9 ===== */
/* 00446140 _fini */

void _fini(void)

{
  crt_run_global_dtors();
  return;
}



/* ===== UNIT END 00446140__fini ===== */
