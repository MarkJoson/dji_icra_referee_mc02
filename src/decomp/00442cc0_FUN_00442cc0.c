/* 00442cc0 param_repair_index (was FUN_00442cc0) */

#define k_param_fd_off 0x40 /* file descriptor offset in the param handle */
#define k_param_rec_size 0xc /* 12-byte on-disk param record */
#define k_param_repair_err 0xffffffff /* -1: seek/read failure */
undefined4 param_repair_index(undefined *param_handle) __asm__("FUN_00442cc0");
undefined4 param_repair_index(undefined *param_handle)

{
  __off_t seek_pos;
  ssize_t nread;
  unsigned char __pad16[16]; unsigned char __frame[80];
#define rec_offset (*( __off_t * )( __frame + 0 ))
#define rec_delta (*( int_u * )( __frame + 4 ))
#define rec_field8 (*( undefined4 * )( __frame + 8 ))

  /* Re-number 12-byte param records so each record offset matches its file position. */
  rec_offset = 0;
  rec_delta = 0;
  rec_field8 = 0;
  if (param_handle == (undefined *)0x0) {
    param_handle = &g_param_default_handle;
  }
  if (-1 < *(int_u *)(param_handle + k_param_fd_off)) {
    while (seek_pos = lseek(*(int_u *)(param_handle + k_param_fd_off),rec_offset,0), -1 < seek_pos) {
      nread = read(*(int_u *)(param_handle + k_param_fd_off),&rec_offset,k_param_rec_size);
      if (nread < 1) {
        return 0;
      }
      if (rec_offset != seek_pos + rec_delta) {
        rec_offset = seek_pos + rec_delta;
        seek_pos = lseek(*(int_u *)(param_handle + k_param_fd_off),seek_pos,0);
        if (seek_pos < 0) {
          return k_param_repair_err;
        }
        write(*(int_u *)(param_handle + k_param_fd_off),&rec_offset,k_param_rec_size);
      }
    }
  }
  return k_param_repair_err;
}


