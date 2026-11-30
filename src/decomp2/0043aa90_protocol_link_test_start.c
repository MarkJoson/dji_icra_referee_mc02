/* 0043aa90 protocol_link_test_start */

undefined4 *
protocol_link_test_start
          (undefined4 param_1,uint param_2,undefined4 param_3,undefined4 param_4,byte param_5)

{
  undefined *puVar1;
  undefined4 *__s;
  undefined2 local_res0;
  
  pthread_mutex_init((pthread_mutex_t *)debug_mutex,(pthread_mutexattr_t *)0x0);
  __s = (undefined4 *)protocol_port_zalloc(0x50);
  if (__s == (undefined4 *)0x0) {
    __s = (undefined4 *)0x0;
  }
  else {
    memset(__s,0,0x50);
    local_res0 = (undefined2)((uint)param_1 >> 0x10);
    *(undefined2 *)(__s + 3) = local_res0;
    *(byte *)(__s + 7) = param_5;
    __s[2] = DAT_00492e94;
    __s[6] = param_2;
    __s[4] = param_3;
    __s[5] = param_4;
    DAT_00492e94 = DAT_00492e94 + 1;
    __s[0x12] = __s + 0x12;
    __s[0x13] = __s + 0x12;
    if (5 < param_5) {
      *(undefined1 *)(__s + 7) = 5;
    }
    if (0x100 < param_2) {
      __s[6] = 0x100;
    }
    pthread_mutex_lock((pthread_mutex_t *)debug_mutex);
    puVar1 = PTR_LOOP_0048a324;
    PTR_LOOP_0048a324 = (undefined *)__s;
    *__s = &PTR_LOOP_0048a320;
    __s[1] = puVar1;
    *(undefined4 **)puVar1 = __s;
    pthread_mutex_unlock((pthread_mutex_t *)debug_mutex);
  }
  return __s;
}


