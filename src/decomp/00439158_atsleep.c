/* 00439158 atsleep */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

undefined4 atsleep(void)

{
  unsigned char __pad16[16]; unsigned char __frame[24];
#define sleep_cmd (*( undefined1 (*)[8] )( __frame + 0 ))
#define send_status (*( undefined4 * )( __frame + 8 ))
#define send_status (*( ret_t * )( __frame + 8 ))

  sleep_cmd[0] = 1;
  send_status = ATSHA_ISendNBytes(sleep_cmd,1);
  atca_delay_ms(1);

}


