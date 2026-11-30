/* 004342cc atcab_random */

int atcab_random(void *param_1)

{
  int iVar1;
  undefined4 uVar2;
  undefined1 uStack_a0;
  unsigned char __pad16[16]; unsigned char __frame[290];
#define local_9f (*( undefined1 * )( __frame + 0 ))
#define local_9d (*( undefined1 * )( __frame + 2 ))
#define local_9c (*( undefined2 * )( __frame + 3 ))
#define local_9a (*( byte * )( __frame + 5 ))
#define local_16 (*( ushort * )( __frame + 137 ))

  undefined1 auStack_99 [131];

  local_9d = 0;
  local_9c = 0;
  iVar1 = atRandom(&uStack_a0);
  if (iVar1 == 0) {
    uVar2 = atGetExecTime(0xe);
    iVar1 = atwake();
    if ((iVar1 == 0) && (iVar1 = atsend(&uStack_a0,local_9f), iVar1 == 0)) {
      atca_delay_ms(uVar2);
      iVar1 = atreceive(&local_9a,local_16);
      if (iVar1 == 0) {
        if (local_16 < 4) {
          iVar1 = 0xe7;
          if (local_16 == 0) goto LAB_004343ac;
        }
        else {
          iVar1 = isATCAError(&local_9a);
          if (iVar1 != 0) goto LAB_004343ac;
          if ((local_9a <= local_16) && (local_9a == 0x23)) {
            if (param_1 != (void *)0x0) {
              memcpy(param_1,auStack_99,0x20);
            }
            goto LAB_004343ac;
          }
        }
        iVar1 = 0xe6;
      }
    }
  }
LAB_004343ac:
  atidle();
  return iVar1;
}


