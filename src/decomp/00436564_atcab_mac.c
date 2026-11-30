/* 00436564 atcab_mac */

int atcab_mac(byte param_1,undefined2 param_2,void *param_3,void *param_4)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  undefined1 uStack_a0;
  unsigned char __pad16[16]; unsigned char __frame[383];
#define local_9f (*( undefined1 * )( __frame + 0 ))
#define local_9d (*( byte * )( __frame + 2 ))
#define local_9c (*( undefined2 * )( __frame + 3 ))
#define local_16 (*( ushort * )( __frame + 137 ))

  undefined1 uStack_9a;
  undefined1 auStack_99 [131];

  if (param_4 == (void *)0x0) {
    iVar1 = 0xe2;
  }
  else {
    local_9d = param_1;
    local_9c = param_2;
    if ((param_1 & 1) == 0) {
      if (param_3 == (void *)0x0) {
        return 0xe2;
      }
      memcpy(&uStack_9a,param_3,0x20);
    }
    iVar1 = atMAC(&uStack_a0);
    if (iVar1 == 0) {
      uVar2 = atGetExecTime(10);
      iVar3 = atwake();
      if ((iVar3 == 0) && (iVar1 = atsend(&uStack_a0,local_9f), iVar1 == 0)) {
        atca_delay_ms(uVar2);
        iVar1 = atreceive(&uStack_9a,local_16);
        if (iVar1 == 0) {
          if (local_16 < 4) {
            iVar1 = (local_16 == 0) + 0xe6;
          }
          else {
            iVar1 = isATCAError(&uStack_9a);
            if (iVar1 == 0) {
              memcpy(param_4,auStack_99,0x20);
            }
          }
        }
      }
    }
  }
  atidle();
  return iVar1;
}


