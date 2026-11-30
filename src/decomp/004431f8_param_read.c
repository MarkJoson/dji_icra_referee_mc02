/* 004431f8 param_read */

#define k_param_mutex_off 0x44 /* mutex offset in the param handle */
#define k_param_fd_off 0x40 /* file descriptor offset in the param handle */
#define k_param_rec_size 0xc /* 12-byte param record */
#define k_param_err (-1) /* -1: generic param failure */

int param_read(undefined *param_handle,int param_id,void *out_buf)

{
  __off_t seek_pos;
  ssize_t nread;
  size_t chunk;
  size_t copy_len;
  int rc;
  size_t remaining;
  pthread_mutex_t *p_mutex;
  undefined1 data_buf [512];
  unsigned char __pad16[16]; unsigned char __frame[732];
extern void dbgv(const char*,unsigned);
#define rec_offset (*( __off_t * )( __frame + 0 ))
#define rec_size (*( int_u * )( __frame + 4 ))
#define rec_id (*( int_u * )( __frame + 8 ))

  { unsigned r; __asm__ volatile("lw %0,1492($30)":"=r"(r)); dbgv("pr_ent",r); }
  /* Scan the record table for param_id and copy its payload into out_buf. */
  rec_offset = 0;
  rec_size = 0;
  rec_id = 0;
  if (param_handle == (undefined *)0x0) {
    param_handle = &g_param_default_handle;
  }
  p_mutex = (pthread_mutex_t *)(param_handle + k_param_mutex_off);
  if (*(int_u *)(param_handle + k_param_fd_off) < 0) {
    rc = k_param_err;
  }
  else {
    pthread_mutex_lock(p_mutex); { unsigned r; __asm__ volatile("lw %0,1492($30)":"=r"(r)); dbgv("pr_lock",r); }
    do {
      seek_pos = lseek(*(int_u *)(param_handle + k_param_fd_off),rec_offset,0); { unsigned r; __asm__ volatile("lw %0,1492($30)":"=r"(r)); dbgv("pr_lseek",r); }
      if (seek_pos < 0) {
        pthread_mutex_unlock(p_mutex); { unsigned r; __asm__ volatile("lw %0,1492($30)":"=r"(r)); dbgv("pr_unl1",r); }
        return k_param_err;
      }
      nread = read(*(int_u *)(param_handle + k_param_fd_off),&rec_offset,k_param_rec_size); { unsigned r; __asm__ volatile("lw %0,1492($30)":"=r"(r)); dbgv("pr_read1",r); }
      if (nread < 1) {
        rc = k_param_err;
        goto LAB_00443308;
      }
    } while (rec_id != param_id);
    if (out_buf != (void *)0x0) {
      remaining = rec_size - k_param_rec_size;
      do {
        chunk = read(*(int_u *)(param_handle + k_param_fd_off),data_buf,remaining); { unsigned r; __asm__ volatile("lw %0,1492($30)":"=r"(r)); dbgv("pr_read2",r); }
        if ((int)chunk < 1) break;
        copy_len = chunk;
        if ((int)remaining < (int)chunk) {
          copy_len = remaining;
        }
        remaining = remaining - chunk;
        memcpy(out_buf,data_buf,copy_len); { unsigned r; __asm__ volatile("lw %0,1492($30)":"=r"(r)); dbgv("pr_mcopy",r); }
        out_buf = (void *)((int)out_buf + chunk);
      } while (0 < (int)remaining);
    }
    rc = rec_size + -k_param_rec_size;
LAB_00443308:
    pthread_mutex_unlock(p_mutex);
  }
  return rc;
}


