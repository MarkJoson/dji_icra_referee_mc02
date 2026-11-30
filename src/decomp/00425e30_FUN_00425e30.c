/* 00425e30 module_mon_get_rootfs_version_cb (was FUN_00425e30) */
#define k_rootfs_ver_cmd 0x140e
void module_mon_get_rootfs_version_cb(undefined4 unused_ctx,int event_msg) __asm__("FUN_00425e30");
void module_mon_get_rootfs_version_cb(undefined4 unused_ctx,int event_msg)

{
  /* wave 2: rootfs_ver_buf* form the 16-byte rootfs version reply buffer. */
  /* wave 2: stack buffers and split packet fields renamed. */
  int ver_len_ret;
  undefined1 sendcfg_ctx [24];
  unsigned char __pad16[16]; unsigned char __frame[5150];
#define rootfs_ver_buf0 (*( undefined4 * )( __frame + 0 ))
#define rootfs_ver_buf1 (*( undefined4 * )( __frame + 4 ))
#define rootfs_ver_buf2 (*( undefined4 * )( __frame + 8 ))
#define rootfs_ver_buf3 (*( undefined4 * )( __frame + 12 ))

  rootfs_ver_buf0 = 0;
  rootfs_ver_buf1 = 0;
  rootfs_ver_buf2 = 0;
  rootfs_ver_buf3 = 0;
  ver_len_ret = get_rootfs_version(&rootfs_ver_buf0,0x10);
  if (-1 < ver_len_ret) {
    protocol_sendcfg_receiver
              (sendcfg_ctx,*(undefined1 *)(event_msg + 8),*(byte *)(event_msg + 9) >> 5,
               *(byte *)(event_msg + 9) & 0x1f);
    protocol_send_v0(sendcfg_ctx,k_rootfs_ver_cmd,&rootfs_ver_buf0,0x10);
  }
  return;
}


