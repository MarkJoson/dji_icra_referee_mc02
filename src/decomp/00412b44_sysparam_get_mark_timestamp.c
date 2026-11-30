/* 00412b44 sysparam_get_mark_timestamp */

void * sysparam_get_mark_timestamp(void *param_1)

{
  unsigned char __pad16[16]; unsigned char __frame[36];
#define local_28 (*( undefined4 * )( __frame + 0 ))
#define local_24 (*( undefined4 * )( __frame + 4 ))
#define local_20 (*( undefined4 * )( __frame + 8 ))
#define local_1c (*( undefined4 * )( __frame + 12 ))
#define local_18 (*( undefined4 * )( __frame + 16 ))
#define local_14 (*( undefined1 * )( __frame + 20 ))

  if ((DAT_0048a881 != -0x1bf600a3) && (DAT_0048a885 != '\x01')) {
    local_28 = 0xe409ff5d;
    local_20 = 0;
    local_1c = 0;
    local_18 = 0;
    local_14 = 0;
    local_24 = 0x1000000;
    sysparam_set_mark_timestamp(&local_28);
    sysparam_save();
  }
  memcpy(param_1,&DAT_0048a881,0x15);
  return param_1;
}


