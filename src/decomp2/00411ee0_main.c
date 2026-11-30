/* 00411ee0 main */

undefined4 main(int param_1,int param_2)

{
  int iVar1;
  undefined **ppuVar2;
  code *pcVar3;
  
  system("date -s \"1971-01-01 01:01\"");
  wifi_info_init();
  module_state_errno_init();
  main_argc = param_1;
  main_argv = heap_malloc(param_1 << 2);
  for (iVar1 = 0; iVar1 < param_1; iVar1 = iVar1 + 1) {
    *(undefined4 *)(main_argv + iVar1 * 4) = *(undefined4 *)(param_2 + iVar1 * 4);
  }
  param_init(0,0,0);
  sysparam_init();
  robot_vtm_tab_init();
  ppuVar2 = &PTR_thread_protocol_init_0044619c;
  pthread_create(&DAT_0048a824,(pthread_attr_t *)0x0,FUN_00412200,(void *)0x0);
  pthread_create((pthread_t *)&DAT_0048a820,(pthread_attr_t *)0x0,FUN_004121a0,(void *)0x0);
  do {
    pcVar3 = (code *)*ppuVar2;
    ppuVar2 = ppuVar2 + 1;
    (*pcVar3)();
  } while (ppuVar2 != (undefined **)"/etc/robomaster/config/loader_param");
  pthread_join(DAT_0048a824,(void **)0x0);
  return 0;
}


