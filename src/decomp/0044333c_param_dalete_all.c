/* 0044333c param_dalete_all */

#define k_param_fd_off 0x40 /* file descriptor offset in the param handle */
#define k_param_mutex_off 0x44 /* mutex offset in the param handle */
#define k_open_read_write_create 0x102 /* O_RDWR|O_CREAT */
#define k_param_file_mode 0x1a4 /* 0644 permissions for param.dat */
#define k_param_err 0xffffffff /* -1: generic param failure */

undefined4 param_dalete_all(char *param_handle)

{
  int fd;
  undefined4 rc;
  char backup_path [72];
  
  /* Truncate param.dat and its backup file, serialized by the handle mutex. */
  if (param_handle == (char *)0x0) {
    param_handle = &g_param_default_handle;
  }
  if (*(int_u *)(param_handle + k_param_fd_off) < 0) {
    rc = k_param_err;
  }
  else {
    strcpy(backup_path,param_handle);
    strcat(backup_path,"~");
    pthread_mutex_lock((pthread_mutex_t *)(param_handle + k_param_mutex_off));
    ftruncate(*(int_u *)(param_handle + k_param_fd_off),0);
    lseek(*(int_u *)(param_handle + k_param_fd_off),0,0);
    rc = *(undefined4 *)(param_handle + k_param_fd_off);
    fd = open(backup_path,k_open_read_write_create,k_param_file_mode);
    if (-1 < fd) {
      ftruncate(fd,0);
      lseek(fd,0,0);
      close(fd);
    }
    pthread_mutex_unlock((pthread_mutex_t *)(param_handle + k_param_mutex_off));
  }
  return rc;
}


