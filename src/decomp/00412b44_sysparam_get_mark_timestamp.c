/* 00412b44 sysparam_get_mark_timestamp */

/* file-local mark-timestamp constants */
#define k_mark_timestamp_magic (-0x1bf600a3) /* first word validating a mark-timestamp block */
#define k_mark_timestamp_default 0xe409ff5d /* default magic written when none is stored */
#define k_mark_timestamp_size 0x15 /* mark-timestamp block bytes */

void * sysparam_get_mark_timestamp(void *out_mark_ts)

{
  unsigned char __pad16[16]; unsigned char __frame[36];
#define mark_ts_buf_magic (*( undefined4 * )( __frame + 0 )) /* magic word */
#define mark_ts_buf_flags (*( undefined4 * )( __frame + 4 ))
#define mark_ts_buf_word8 (*( undefined4 * )( __frame + 8 ))
#define mark_ts_buf_word12 (*( undefined4 * )( __frame + 12 ))
#define mark_ts_buf_word16 (*( undefined4 * )( __frame + 16 ))
#define mark_ts_buf_byte20 (*( undefined1 * )( __frame + 20 ))

  if ((g_sysparam_mark_timestamp != k_mark_timestamp_magic) && (g_sysparam_mark_timestamp_valid != '\x01')) {
    mark_ts_buf_magic = k_mark_timestamp_default;
    mark_ts_buf_word8 = 0;
    mark_ts_buf_word12 = 0;
    mark_ts_buf_word16 = 0;
    mark_ts_buf_byte20 = 0;
    mark_ts_buf_flags = 0x1000000;
    sysparam_set_mark_timestamp(&mark_ts_buf_magic);
    sysparam_save();
  }
  memcpy(out_mark_ts,&g_sysparam_mark_timestamp,k_mark_timestamp_size);
  return out_mark_ts;
}


