/* 00434808 atcab_verify */

int atcab_verify(char param_1,undefined2 param_2,void *param_3,void *param_4,void *param_5)

{
  void *pvVar1;
  int iVar2;
  undefined4 uVar3;
  size_t __n;
  undefined1 uStack_a0;
  unsigned char __pad16[16]; unsigned char __frame[383];
#define local_9f (*( undefined1 * )( __frame + 0 ))
#define local_9d (*( char * )( __frame + 2 ))
#define local_9c (*( undefined2 * )( __frame + 3 ))
#define local_16 (*( ushort * )( __frame + 137 ))

  undefined1 auStack_9a [64];
  undefined1 auStack_5a [68];

  if (param_3 == (void *)0x0) {
    return 0xe2;
  }
  pvVar1 = param_4;
  if (((param_1 == '\x02') || (pvVar1 = param_5, param_1 == '\x03')) && (pvVar1 == (void *)0x0)) {
    return 0xe2;
  }
  local_9d = param_1;
  local_9c = param_2;
  memcpy(auStack_9a,param_3,0x40);
  if (param_1 == '\x02') {
    __n = 0x40;
  }
  else {
    if (param_5 == (void *)0x0) goto LAB_004348a0;
    __n = 0x13;
    param_4 = param_5;
  }
  memcpy(auStack_5a,param_4,__n);
LAB_004348a0:
  iVar2 = atVerify(&uStack_a0);
  if (iVar2 == 0) {
    uVar3 = atGetExecTime(0x13);
    iVar2 = atwake();
    if ((iVar2 == 0) && (iVar2 = atsend(&uStack_a0,local_9f), iVar2 == 0)) {
      atca_delay_ms(uVar3);
      iVar2 = atreceive(auStack_9a,local_16);
      if (iVar2 == 0) {
        if (local_16 < 4) {
          iVar2 = (local_16 == 0) + 0xe6;
        }
        else {
          iVar2 = isATCAError(auStack_9a);
        }
      }
    }
  }
  atidle();
  return iVar2;
}


