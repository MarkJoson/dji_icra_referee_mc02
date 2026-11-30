/* 004368a8 atcab_derivekey */

int atcab_derivekey(undefined1 param_1,undefined2 param_2,void *param_3)

{
  int iVar1;
  undefined4 uVar2;
  undefined1 uStack_a0;
  unsigned char __pad16[16]; unsigned char __frame[383];
#define local_9f (*( undefined1 * )( __frame + 0 ))
#define local_9d (*( undefined1 * )( __frame + 2 ))
#define local_9c (*( undefined2 * )( __frame + 3 ))
#define local_16 (*( ushort * )( __frame + 137 ))

  undefined1 auStack_9a [132];

  local_9d = param_1;
  local_9c = param_2;
  if (param_3 != (void *)0x0) {
    memcpy(auStack_9a,param_3,0x20);
  }
  iVar1 = atDeriveKey(&uStack_a0,param_3 != (void *)0x0);
  if (iVar1 == 0) {
    uVar2 = atGetExecTime(3);
    iVar1 = atwake();
    if ((iVar1 == 0) && (iVar1 = atsend(&uStack_a0,local_9f), iVar1 == 0)) {
      atca_delay_ms(uVar2);
      iVar1 = atreceive(auStack_9a,local_16);
      if (iVar1 == 0) {
        if (local_16 < 4) {
          iVar1 = (local_16 == 0) + 0xe6;
        }
        else {
          iVar1 = isATCAError(auStack_9a);
        }
      }
    }
  }
  atidle();
  return iVar1;
}


