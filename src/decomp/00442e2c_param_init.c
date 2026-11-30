/* 00442e2c param_init */

#define k_param_path_size 0x40 /* path buffer size; fd lives at this handle offset */
#define k_param_mutex_off 0x44 /* mutex offset in the param handle */
#define k_open_read_write_create 0x102 /* O_RDWR|O_CREAT */
#define k_param_file_mode 0x1a4 /* 0644 permissions for param.dat */
#define k_param_path_last 0x3f /* last index of the path buffer */
#define k_param_err (-1) /* -1: generic param failure */

int param_init(char *param_handle,void *path,size_t path_len)

{ extern void dbgv(const char*,unsigned); unsigned exp_ra;
  int fd;
  int rc;
  char backup_path [72];
  
  { __asm__ volatile("move %0,$31":"=r"(exp_ra)); }
  /* Param handle layout: path buffer, then fd, then mutex; open or create the backing file. */
  if (param_handle == (char *)0x0) {
    param_handle = &g_param_default_handle;
  }
  if (path == (void *)0x0) {
    strncpy(param_handle,"/etc/robomaster/config/param.dat",k_param_path_size);
  }
  else if ((int)path_len < k_param_path_size) {
    memcpy(param_handle,path,path_len);
    *(undefined1 *)((int)path + path_len) = 0;
  }
  else {
    memcpy(param_handle,path,k_param_path_size);
    *(undefined1 *)((int)path + k_param_path_last) = 0;
  }
  { unsigned r; __asm__ volatile("lw %0,156($30)":"=r"(r)); if(r!=exp_ra) dbgv("pi_chg_pre",r); }
  fd = open(param_handle,k_open_read_write_create,k_param_file_mode);
  *(int_u *)(param_handle + k_param_path_size) = fd;
  { unsigned r; __asm__ volatile("lw %0,156($30)":"=r"(r)); if(r!=exp_ra) dbgv("pi_chg_open",r); }
  rc = k_param_err;
  if (fd < 0) {
    strcpy(backup_path,param_handle);
    strcat(backup_path,"~");
    rc = rename(backup_path,param_handle);
    if (rc == 0) {
      { unsigned r; __asm__ volatile("lw %0,156($30)":"=r"(r)); if(r!=exp_ra) dbgv("pi_chg_pre",r); }
  fd = open(param_handle,k_open_read_write_create,k_param_file_mode);
      *(int_u *)(param_handle + k_param_path_size) = fd;
  { unsigned r; __asm__ volatile("lw %0,156($30)":"=r"(r)); if(r!=exp_ra) dbgv("pi_chg_open",r); }
      if (fd == k_param_err) {
        return k_param_err;
      }
    }
  }
  { unsigned r; __asm__ volatile("lw %0,156($30)":"=r"(r)); if(r!=exp_ra) dbgv("pi_chg_mid",r); }
  param_repair_index(param_handle);
  { unsigned r; __asm__ volatile("lw %0,156($30)":"=r"(r)); if(r!=exp_ra) dbgv("pi_chg_fun",r); }
  fd = pthread_mutex_init((pthread_mutex_t *)(param_handle + k_param_mutex_off),(pthread_mutexattr_t *)0x0);
  { unsigned r; __asm__ volatile("lw %0,156($30)":"=r"(r)); if(r!=exp_ra) dbgv("pi_chg_mtx",r); }
  if (fd != 0) {
    rc = k_param_err;
  }
  { unsigned r,sa,sb; __asm__ volatile("lw %0,156($30)":"=r"(r)); __asm__ volatile("move %0,$29":"=r"(sa)); __asm__ volatile("move %0,$30":"=r"(sb));
    if(r!=exp_ra) dbgv("pi_chg_ret",r); if(sa!=sb){ dbgv("pi_sp",sa); dbgv("pi_fp",sb); __asm__ volatile("lw %0,148($29)":"=r"(r)); if(r!=exp_ra) dbgv("pi_chg_sp",r); }
  }
  return rc;
}


