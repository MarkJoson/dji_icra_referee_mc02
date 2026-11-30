/* 004367ac atcab_hmac */

int atcab_hmac(undefined1 param_1,undefined2 param_2,void *param_3)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  undefined1 uStack_a0;
  unsigned char __pad16[16]; unsigned char __frame[290];
#define local_9f (*( undefined1 * )( __frame + 0 ))
#define local_9d (*( undefined1 * )( __frame + 2 ))
#define local_9c (*( undefined2 * )( __frame + 3 ))
#define local_16 (*( ushort * )( __frame + 137 ))

  undefined1 uStack_9a;
  undefined1 auStack_99 [131];

  iVar3 = 0xe2;
  if (param_3 != (void *)0x0) {
    local_9d = param_1;
    local_9c = param_2;
    iVar3 = atHMAC(&uStack_a0);
    if (iVar3 == 0) {
      uVar1 = atGetExecTime(3);
      iVar2 = atwake();
      if ((iVar2 == 0) && (iVar3 = atsend(&uStack_a0,local_9f), iVar3 == 0)) {
        atca_delay_ms(uVar1);
        iVar3 = atreceive(&uStack_9a,local_16);
        if (iVar3 == 0) {
          if (local_16 < 4) {
            iVar3 = 0xe7;
            if (local_16 == 0) goto LAB_00436884;
          }
          else {
            iVar3 = isATCAError(&uStack_9a);
            if (iVar3 != 0) goto LAB_00436884;
            if (local_16 == 0x23) {
              memcpy(param_3,auStack_99,0x20);
              goto LAB_00436884;
            }
          }
          iVar3 = 0xe6;
        }
      }
    }
  }
LAB_00436884:
  atidle();
  return iVar3;
}


