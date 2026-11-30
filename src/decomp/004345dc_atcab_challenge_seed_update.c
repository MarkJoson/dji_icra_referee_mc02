/* 004345dc atcab_challenge_seed_update */

int atcab_challenge_seed_update(void *param_1,void *param_2)

{
  undefined4 uVar1;
  int iVar2;
  undefined1 uStack_a0;
  unsigned char __pad16[16]; unsigned char __frame[383];
#define local_9f (*( undefined1 * )( __frame + 0 ))
#define local_9d (*( undefined1 * )( __frame + 2 ))
#define local_9c (*( undefined2 * )( __frame + 3 ))
#define local_16 (*( ushort * )( __frame + 137 ))

  undefined1 uStack_9a;
  undefined1 auStack_99 [131];

  if (param_1 == (void *)0x0) {
    iVar2 = 0xe2;
  }
  else {
    iVar2 = 0xe2;
    if (param_2 != (void *)0x0) {
      local_9d = 0;
      local_9c = 0;
      memcpy(&uStack_9a,param_1,0x14);
      iVar2 = atNonce(&uStack_a0);
      if (iVar2 == 0) {
        uVar1 = atGetExecTime(0xb);
        iVar2 = atwake();
        if ((iVar2 == 0) && (iVar2 = atsend(&uStack_a0,local_9f), iVar2 == 0)) {
          atca_delay_ms(uVar1);
          iVar2 = atreceive(&uStack_9a,local_16);
          if (iVar2 == 0) {
            if (local_16 < 4) {
              iVar2 = (local_16 == 0) + 0xe6;
            }
            else {
              iVar2 = isATCAError(&uStack_9a);
              if (iVar2 == 0) {
                memcpy(param_2,auStack_99,0x20);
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


