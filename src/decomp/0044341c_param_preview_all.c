/* 0044341c param_preview_all */

#define k_param_fd_off 0x40 /* file descriptor offset in the param handle */
#define k_param_mutex_off 0x44 /* mutex offset in the param handle */
#define k_param_rec_size 0xc /* 12-byte param record */
#define k_param_preview_read_len 0x1ff /* payload read bound */

void param_preview_all(undefined *param_handle)

{
  __off_t seek_pos;
  ssize_t nread;
  undefined1 data_buf [512];
  unsigned char __pad16[16]; unsigned char __frame[28];
#define rec_hdr (*( __off_t (*)[5] )( __frame + 0 ))
  /* Walk all param records: read each header and payload chunk. */
  rec_hdr[0] = 0;
  rec_hdr[1] = 0;
  rec_hdr[2] = 0;
  if (param_handle == (undefined *)0x0) {
    param_handle = &g_param_default_handle;
  }
  if (-1 < *(int_u *)(param_handle + k_param_fd_off)) {
    pthread_mutex_lock((pthread_mutex_t *)(param_handle + k_param_mutex_off));
    while( true ) {
      seek_pos = lseek(*(int_u *)(param_handle + k_param_fd_off),rec_hdr[0],0);
      if (seek_pos < 0) break;
      nread = read(*(int_u *)(param_handle + k_param_fd_off),rec_hdr,k_param_rec_size);
      if (nread == 0) {
        pthread_mutex_unlock((pthread_mutex_t *)(param_handle + k_param_mutex_off));
        return;
      }
      nread = read(*(int_u *)(param_handle + k_param_fd_off),data_buf,k_param_preview_read_len);
      if (0 < nread) {
        data_buf[nread] = 0;
      }
    }
  }
  return;
}


