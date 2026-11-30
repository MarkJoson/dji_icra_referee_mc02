/* 0044203c get_popen_result */

#define k_popen_err 0xffffffff /* -1: popen/lock/fread failure */

size_t get_popen_result(char *cmd,void *out_buf,size_t buf_len,char wait_lock)

{
  int rc;
  FILE *pipe;
  size_t nread;
  char *err_text;
  
  /* Run cmd through popen under the fix_system mutex and read up to buf_len bytes. */
  if ((cmd == (char *)0x0) || (out_buf == (void *)0x0)) {
    err_text = "pointer is null";
  }
  else {
    if (0 < (int)buf_len) {
      if (g_fix_system_mutex_inited == '\0') {
        rc = pthread_mutex_init((pthread_mutex_t *)&g_fix_system_mutex,(pthread_mutexattr_t *)0x0);
        if (rc != 0) {
          return k_popen_err;
        }
        g_fix_system_mutex_inited = '\x01';
      }
      if (wait_lock == '\0') {
        rc = pthread_mutex_trylock((pthread_mutex_t *)&g_fix_system_mutex);
        if (rc != 0) {
          return k_popen_err;
        }
      }
      else {
        pthread_mutex_lock((pthread_mutex_t *)&g_fix_system_mutex);
      }
      pipe = popen(cmd,"r");
      if (pipe == (FILE *)0x0) {
        nread = k_popen_err;
        puts("popen ERROR");
      }
      else {
        nread = fread(out_buf,1,buf_len,pipe);
        pclose(pipe);
      }
      pthread_mutex_unlock((pthread_mutex_t *)&g_fix_system_mutex);
      return nread;
    }
    err_text = "lenght is null";
  }
  puts(err_text);
  return k_popen_err;
}


