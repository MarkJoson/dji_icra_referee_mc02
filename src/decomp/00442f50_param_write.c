/* 00442f50 param_write */

#define k_param_rec_size 0xc /* 12-byte param record */
#define k_param_fd_off 0x40 /* file descriptor offset in the param handle */
#define k_param_mutex_off 0x44 /* mutex offset in the param handle */
#define k_open_write_create_trunc 0x301 /* O_WRONLY|O_CREAT|O_TRUNC */
#define k_param_file_mode 0x1a4 /* 0644 permissions for param.dat */
#define k_open_read_write 2 /* O_RDWR */
#define k_param_copy_all 0xffffffff /* copy the rest of the file (size -1) */

int param_write(char *param_handle,int param_id,void *data,size_t data_len)

{
  __off_t seek_pos;
  ssize_t nread;
  int cmp_rc;
  __off_t file_start;
  int fd;
  pthread_mutex_t *p_mutex;
  char scratch_buf [68];
  unsigned char __pad16[16]; unsigned char __frame[80];
#define rec_offset (*( __off_t * )( __frame + 0 ))
#define rec_size (*( int_u * )( __frame + 4 ))
#define rec_id (*( undefined4 * )( __frame + 8 ))

  /* Update or append a param record; rewrite the file through a temporary when the size changes. */
  rec_offset = 0;
  rec_size = 0;
  rec_id = 0;
  if (param_id == 0) {
    return -1;
  }
  if (param_handle == (char *)0x0) {
    param_handle = &g_param_default_handle;
  }
  p_mutex = (pthread_mutex_t *)(param_handle + k_param_mutex_off);
  if (*(int_u *)(param_handle + k_param_fd_off) < 0) {
    return -1;
  }
  pthread_mutex_lock(p_mutex);
  do {
    seek_pos = lseek(*(int_u *)(param_handle + k_param_fd_off),rec_offset,0);
    if (seek_pos < 0) goto LAB_00443138;
    rec_size = 0;
    nread = read(*(int_u *)(param_handle + k_param_fd_off),&rec_offset,k_param_rec_size);
    if (nread == 0) {
      fd = 0;
      if (data_len == 0) goto LAB_004431b0;
      rec_size = data_len + k_param_rec_size;
      rec_offset = seek_pos + rec_size;
      rec_id = param_id;
      write(*(int_u *)(param_handle + k_param_fd_off),&rec_offset,k_param_rec_size);
      goto LAB_00443074;
    }
  } while (rec_id != param_id);
  if (rec_size - 0xcU == data_len) {
    cmp_rc = memcmp(scratch_buf + 0x50,data,data_len);
    fd = 0;
    if (cmp_rc == 0) goto LAB_004431b0;
    seek_pos = lseek(*(int_u *)(param_handle + k_param_fd_off),seek_pos + k_param_rec_size,0);
    if (-1 < seek_pos) {
LAB_00443074:
      fd = 0;
      write(*(int_u *)(param_handle + k_param_fd_off),data,data_len);
      goto LAB_004431b0;
    }
    goto LAB_00443138;
  }
  strcpy(scratch_buf,param_handle);
  strcat(scratch_buf,"~");
  fd = open(scratch_buf,k_open_write_create_trunc,k_param_file_mode);
  if (fd == -1) {
LAB_004430c4:
    fd = -1;
LAB_004431b0:
    pthread_mutex_unlock(p_mutex);
    return fd >> 0x1f;
  }
  file_start = lseek(*(int_u *)(param_handle + k_param_fd_off),0,0);
  if (-1 < file_start) {
    param_fd_copy(fd,*(undefined4 *)(param_handle + k_param_fd_off),seek_pos);
    if (data_len != 0) {
      rec_size = data_len + k_param_rec_size;
      write(fd,&rec_offset,k_param_rec_size);
      write(fd,data,data_len);
    }
    seek_pos = lseek(*(int_u *)(param_handle + k_param_fd_off),rec_offset,0);
    if (-1 < seek_pos) {
      param_fd_copy(fd,*(undefined4 *)(param_handle + k_param_fd_off),k_param_copy_all);
      close(fd);
      close(*(int_u *)(param_handle + k_param_fd_off));
      fd = unlink(param_handle);
      if ((fd != 0) || (fd = rename(scratch_buf,param_handle), fd != 0)) goto LAB_004431b0;
      cmp_rc = open(param_handle,k_open_read_write,k_param_file_mode);
      *(int_u *)(param_handle + k_param_fd_off) = cmp_rc;
      if (cmp_rc != -1) {
        param_repair_index(param_handle);
        goto LAB_004431b0;
      }
      goto LAB_004430c4;
    }
  }
  close(fd);
LAB_00443138:
  pthread_mutex_unlock(p_mutex);
  return -1;
}


