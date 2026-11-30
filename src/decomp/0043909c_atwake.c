/* 0043909c atwake */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

int atwake(void)

{
  int status;
  int cmp_result;
  undefined1 wake_token [4];
  unsigned char __pad16[16]; unsigned char __frame[19];
#define rsp_byte0 (*( undefined1 * )( __frame + 0 ))
#define rsp_byte1 (*( undefined1 * )( __frame + 1 ))
#define rsp_byte2 (*( undefined1 * )( __frame + 2 ))
#define rsp_byte3 (*( undefined1 * )( __frame + 3 ))

  rsp_byte0 = 0;
  rsp_byte1 = 0;
  rsp_byte2 = 0;
  rsp_byte3 = 0;
  memcpy(wake_token,&k_atca_wake_resp_token,4);
  ATSHA_i2c_send_wake_token();
  atca_delay_ms(3);
  status = ATSHA_IRcvNBytes(&rsp_byte0,4);
  if ((status == 0) && (cmp_result = memcmp(&rsp_byte0,wake_token,4), cmp_result != 0)) {
    status = 0xd0;
  }
  return status;
}


