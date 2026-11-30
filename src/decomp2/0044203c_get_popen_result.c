/* 0044203c get_popen_result */

size_t get_popen_result(char *param_1,void *param_2,size_t param_3,char param_4)

{
  int iVar1;
  FILE *__stream;
  size_t sVar2;
  char *__s;
  
  if ((param_1 == (char *)0x0) || (param_2 == (void *)0x0)) {
    __s = "pointer is null";
  }
  else {
    if (0 < (int)param_3) {
      if (DAT_01893758 == '\0') {
        iVar1 = pthread_mutex_init((pthread_mutex_t *)&DAT_01893740,(pthread_mutexattr_t *)0x0);
        if (iVar1 != 0) {
          return 0xffffffff;
        }
        DAT_01893758 = '\x01';
      }
      if (param_4 == '\0') {
        iVar1 = pthread_mutex_trylock((pthread_mutex_t *)&DAT_01893740);
        if (iVar1 != 0) {
          return 0xffffffff;
        }
      }
      else {
        pthread_mutex_lock((pthread_mutex_t *)&DAT_01893740);
      }
      __stream = popen(param_1,"r");
      if (__stream == (FILE *)0x0) {
        sVar2 = 0xffffffff;
        puts("popen ERROR");
      }
      else {
        sVar2 = fread(param_2,1,param_3,__stream);
        pclose(__stream);
      }
      pthread_mutex_unlock((pthread_mutex_t *)&DAT_01893740);
      return sVar2;
    }
    __s = "lenght is null";
  }
  puts(__s);
  return 0xffffffff;
}


