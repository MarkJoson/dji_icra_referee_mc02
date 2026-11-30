/* 004346ec atcab_nonce_base */

int atcab_nonce_base(char param_1,void *param_2,void *param_3)

{
  int iVar1;
  undefined4 uVar2;
  size_t __n;
  undefined1 uStack_a0;
  unsigned char __pad16[16]; unsigned char __frame[383];
#define local_9f (*( undefined1 * )( __frame + 0 ))
#define local_9d (*( char * )( __frame + 2 ))
#define local_9c (*( undefined2 * )( __frame + 3 ))
#define local_16 (*( ushort * )( __frame + 137 ))

  undefined1 uStack_9a;
  undefined1 auStack_99 [131];

  local_9c = 0;
  if (param_1 == '\x03') {
    __n = 0x20;
  }
  else {
    __n = 0x14;
  }
  local_9d = param_1;
  memcpy(&uStack_9a,param_2,__n);
  iVar1 = atNonce(&uStack_a0);
  if (iVar1 == 0) {
    uVar2 = atGetExecTime(0xb);
    iVar1 = atwake();
    if ((iVar1 == 0) && (iVar1 = atsend(&uStack_a0,local_9f), iVar1 == 0)) {
      atca_delay_ms(uVar2);
      iVar1 = atreceive(&uStack_9a,local_16);
      if (iVar1 == 0) {
        if (local_16 < 4) {
          iVar1 = (local_16 == 0) + 0xe6;
        }
        else {
          iVar1 = isATCAError(&uStack_9a);
          if (((iVar1 == 0) && (param_3 != (void *)0x0)) && (0x22 < local_16)) {
            memcpy(param_3,auStack_99,0x20);
          }
        }
      }
    }
  }
  atidle();
  return iVar1;
}


