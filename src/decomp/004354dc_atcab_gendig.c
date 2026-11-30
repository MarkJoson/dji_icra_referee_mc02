/* 004354dc atcab_gendig */

int atcab_gendig(char param_1,undefined2 param_2,void *param_3,byte param_4)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  undefined1 uStack_a0;
  unsigned char __pad16[16]; unsigned char __frame[383];
#define local_9f (*( undefined1 * )( __frame + 0 ))
#define local_9d (*( char * )( __frame + 2 ))
#define local_9c (*( undefined2 * )( __frame + 3 ))
#define local_16 (*( ushort * )( __frame + 137 ))

  undefined1 auStack_9a [132];

  if ((param_4 != 0) && (param_3 == (void *)0x0)) {
    return 0xe2;
  }
  local_9d = param_1;
  local_9c = param_2;
  if (param_1 == '\x03') {
    uVar3 = 0;
    if (0x1f < param_4) {
      memcpy(auStack_9a,param_3,0x20);
      uVar3 = 0;
    }
  }
  else {
    uVar3 = 0;
    if ((param_1 == '\x02') && (uVar3 = 0, 3 < param_4)) {
      uVar3 = 1;
      memcpy(auStack_9a,param_3,4);
    }
  }
  iVar1 = atGenDig(&uStack_a0,uVar3);
  if (iVar1 == 0) {
    uVar3 = atGetExecTime(5);
    iVar2 = atwake();
    if ((iVar2 == 0) && (iVar1 = atsend(&uStack_a0,local_9f), iVar1 == 0)) {
      atca_delay_ms(uVar3);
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


