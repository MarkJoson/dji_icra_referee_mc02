/* 00412948 sysparam_set_remember_ssid */

/* file-local SSID constant */
#define k_ssid_max_len 0x18 /* stored SSID field size */

void sysparam_set_remember_ssid(char *ssid)

{
  int compare_result;
  
  compare_result = strncmp(&g_sysparam_remember_ssid,ssid,k_ssid_max_len);
  if (compare_result == 0) {
    return;
  }
  pthread_mutex_lock((pthread_mutex_t *)&g_sysparam_mutex);
  memset(&g_sysparam_remember_ssid,0,k_ssid_max_len);
  strncpy(&g_sysparam_remember_ssid,ssid,k_ssid_max_len);
  g_sysparam_ssid_tail2 = 0;
  g_sysparam_dirty = 1;
  pthread_mutex_unlock((pthread_mutex_t *)&g_sysparam_mutex);
  return;
}


