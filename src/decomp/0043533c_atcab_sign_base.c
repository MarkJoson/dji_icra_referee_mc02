/* 0043533c atcab_sign_base */

int atcab_sign_base(undefined1 param_1,undefined2 param_2,void *param_3)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  undefined1 uStack_a0;
  unsigned char __pad16[16]; unsigned char __frame[383];
#define local_9f (*( undefined1 * )( __frame + 0 ))
#define local_9d (*( undefined1 * )( __frame + 2 ))
#define local_9c (*( undefined2 * )( __frame + 3 ))
#define local_9a (*( byte * )( __frame + 5 ))
#define local_16 (*( ushort * )( __frame + 137 ))

  undefined1 auStack_99 [131];

  if (param_3 == (void *)0x0) {
    return 0xe2;
  }
  local_9d = param_1;
  local_9c = param_2;
  iVar1 = atSign(&uStack_a0);
  iVar4 = iVar1;
  if (iVar1 == 0) {
    uVar2 = atGetExecTime(0x11);
    iVar3 = atwake();
    if ((iVar3 == 0) && (iVar4 = atsend(&uStack_a0,local_9f), iVar4 == 0)) {
      atca_delay_ms(uVar2);
      iVar4 = atreceive(&local_9a,local_16);
      if (iVar4 == 0) {
        if (local_16 < 4) {
          iVar4 = (local_16 == 0) + 0xe6;
        }
        else {
          iVar4 = isATCAError(&local_9a);
          if (iVar4 == 0) {
            iVar4 = iVar1;
            if (4 < local_9a) {
              memcpy(param_3,auStack_99,local_9a - 3);
            }
          }
        }
      }
    }
  }
  atidle();
  return iVar4;
}


