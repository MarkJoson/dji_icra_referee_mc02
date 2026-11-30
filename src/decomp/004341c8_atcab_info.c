/* 004341c8 atcab_info */

int atcab_info(void *param_1)

{
  int iVar1;
  undefined4 uVar2;
  undefined1 uStack_a0;
  unsigned char __pad16[16]; unsigned char __frame[383];
#define local_9f (*( undefined1 * )( __frame + 0 ))
#define local_9d (*( undefined1 * )( __frame + 2 ))
#define local_9c (*( undefined2 * )( __frame + 3 ))
#define local_16 (*( ushort * )( __frame + 137 ))

  undefined1 uStack_9a;
  undefined1 auStack_99 [131];

  local_9d = 0;
  local_9c = 0;
  if (param_1 == (void *)0x0) {
    iVar1 = 0xe2;
    goto LAB_00434298;
  }
  iVar1 = atInfo(&uStack_a0);
  if (iVar1 == 0) {
    uVar2 = atGetExecTime(8);
    iVar1 = atwake();
    if ((iVar1 == 0) && (iVar1 = atsend(&uStack_a0,local_9f), iVar1 == 0)) {
      atca_delay_ms(uVar2);
      iVar1 = atreceive(&uStack_9a,local_16);
      if (iVar1 == 0) {
        if (local_16 < 4) {
          iVar1 = (local_16 == 0) + 0xe6;
          goto LAB_00434298;
        }
        iVar1 = isATCAError(&uStack_9a);
        if (iVar1 == 0) {
          memcpy(param_1,auStack_99,4);
          goto LAB_00434298;
        }
      }
    }
  }
  if (iVar1 == 0xf0) {
    return 0xf0;
  }
LAB_00434298:
  atidle();
  return iVar1;
}


