/* 0043501c atcab_write */

int atcab_write(char param_1,undefined2 param_2,void *param_3,void *param_4)

{
  int iVar1;
  undefined4 uVar2;
  undefined1 uStack_a0;
  unsigned char __pad16[16]; unsigned char __frame[383];
#define local_9f (*( undefined1 * )( __frame + 0 ))
#define local_9d (*( char * )( __frame + 2 ))
#define local_9c (*( undefined2 * )( __frame + 3 ))
#define local_16 (*( ushort * )( __frame + 137 ))

  undefined1 auStack_9a [32];
  undefined1 auStack_7a [100];

  if (param_3 == (void *)0x0) {
    return 0xe2;
  }
  local_9d = param_1;
  local_9c = param_2;
  if (param_1 < '\0') {
    memcpy(auStack_9a,param_3,0x20);
    if (param_4 != (void *)0x0) {
      memcpy(auStack_7a,param_4,0x20);
      uVar2 = 1;
      goto LAB_00435090;
    }
  }
  else {
    memcpy(auStack_9a,param_3,4);
  }
  uVar2 = 0;
LAB_00435090:
  iVar1 = atWrite(&uStack_a0,uVar2);
  if (iVar1 == 0) {
    uVar2 = atGetExecTime(0x14);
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


