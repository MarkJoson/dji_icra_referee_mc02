/* 00434b90 atcab_ecdh */

int atcab_ecdh(undefined2 param_1,void *param_2,void *param_3)

{
  undefined4 uVar1;
  int iVar2;
  undefined1 uStack_a8;
  unsigned char __pad16[16]; unsigned char __frame[383];
#define local_a7 (*( undefined1 * )( __frame + 0 ))
#define local_a5 (*( undefined1 * )( __frame + 2 ))
#define local_a4 (*( undefined2 * )( __frame + 3 ))
#define local_1e (*( ushort * )( __frame + 137 ))

  undefined1 uStack_a2;
  undefined1 auStack_a1 [131];

  if (param_2 == (void *)0x0) {
    iVar2 = 0xe2;
  }
  else {
    iVar2 = 0xe2;
    if (param_3 != (void *)0x0) {
      memset(param_3,0,0x20);
      local_a5 = 0;
      local_a4 = param_1;
      memcpy(&uStack_a2,param_2,0x40);
      iVar2 = atECDH(&uStack_a8);
      if (iVar2 == 0) {
        uVar1 = atGetExecTime(4);
        iVar2 = atwake();
        if ((iVar2 == 0) && (iVar2 = atsend(&uStack_a8,local_a7), iVar2 == 0)) {
          atca_delay_ms(uVar1);
          iVar2 = atreceive(&uStack_a2,local_1e);
          if (iVar2 == 0) {
            if (local_1e < 4) {
              iVar2 = (local_1e == 0) + 0xe6;
            }
            else {
              iVar2 = isATCAError(&uStack_a2);
              if (iVar2 == 0) {
                memcpy(param_3,auStack_a1,0x20);
              }
            }
          }
        }
      }
    }
  }
  atidle();
  return iVar2;
}


