/* 0043909c atwake */

int atwake(void)

{
  int iVar1;
  int iVar2;
  undefined1 auStack_10 [4];
  unsigned char __pad16[16]; unsigned char __frame[19];
#define local_c (*( undefined1 * )( __frame + 0 ))
#define local_b (*( undefined1 * )( __frame + 1 ))
#define local_a (*( undefined1 * )( __frame + 2 ))
#define local_9 (*( undefined1 * )( __frame + 3 ))

  local_c = 0;
  local_b = 0;
  local_a = 0;
  local_9 = 0;
  memcpy(auStack_10,&DAT_00473720,4);
  ATSHA_i2c_send_wake_token();
  atca_delay_ms(3);
  iVar1 = ATSHA_IRcvNBytes(&local_c,4);
  if ((iVar1 == 0) && (iVar2 = memcmp(&local_c,auStack_10,4), iVar2 != 0)) {
    iVar1 = 0xd0;
  }
  return iVar1;
}


