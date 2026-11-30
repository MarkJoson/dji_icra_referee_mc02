/* 0043136c WIFI_Init */

int WIFI_Init(void)

{
  uint time_seed;
  int mutex_status;
  
  time_seed = time((time_t *)0x0);
  srand(time_seed);
  mutex_status = pthread_mutex_init((pthread_mutex_t *)&g_wifi_mutex,(pthread_mutexattr_t *)0x0);
  return -(uint)(mutex_status != 0);
}


