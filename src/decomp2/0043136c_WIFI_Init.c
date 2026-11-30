/* 0043136c WIFI_Init */

int WIFI_Init(void)

{
  uint __seed;
  int iVar1;
  
  __seed = time((time_t *)0x0);
  srand(__seed);
  iVar1 = pthread_mutex_init((pthread_mutex_t *)&DAT_0048a2a4,(pthread_mutexattr_t *)0x0);
  return -(uint)(iVar1 != 0);
}


