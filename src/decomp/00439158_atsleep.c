/* 00439158 atsleep */

undefined4 atsleep(void)

{
  unsigned char __pad16[16]; unsigned char __frame[24];
#define local_18 (*( undefined1 (*)[8] )( __frame + 0 ))
#define local_10 (*( undefined4 * )( __frame + 8 ))
#define local_10 (*( ret_t * )( __frame + 8 ))

  local_18[0] = 1;
  local_10 = ATSHA_ISendNBytes(local_18,1);
  atca_delay_ms(1);

}


