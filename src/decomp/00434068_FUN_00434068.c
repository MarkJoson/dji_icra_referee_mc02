/* 00434068 FUN_00434068 */

int FUN_00434068(undefined1 param_1,size_t param_2,void *param_3,void *param_4)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  undefined1 uStack_a0;
  unsigned char __pad16[16]; unsigned char __frame[290];
#define local_9f (*( undefined1 * )( __frame + 0 ))
#define local_9d (*( undefined1 * )( __frame + 2 ))
#define local_9c (*( undefined2 * )( __frame + 3 ))
#define local_16 (*( ushort * )( __frame + 137 ))

  undefined1 uStack_9a;
  undefined1 auStack_99 [131];

  local_9c = (undefined2)param_2;
  local_9d = param_1;
  memcpy(&uStack_9a,param_3,param_2);
  iVar1 = atSHA(&uStack_a0);
  iVar4 = iVar1;
  if (iVar1 == 0) {
    uVar2 = atGetExecTime(0x10);
    iVar3 = atwake();
    if ((iVar3 == 0) && (iVar4 = atsend(&uStack_a0,local_9f), iVar4 == 0)) {
      atca_delay_ms(uVar2);
      iVar4 = atreceive(&uStack_9a,local_16);
      if (iVar4 == 0) {
        if (local_16 < 4) {
          iVar4 = 0xe7;
          if (local_16 == 0) goto LAB_00434160;
        }
        else {
          iVar4 = isATCAError(&uStack_9a);
          if ((iVar4 != 0) || (iVar4 = iVar1, local_16 == 4)) goto LAB_00434160;
          if (local_16 == 0x23) {
            if (param_4 != (void *)0x0) {
              memcpy(param_4,auStack_99,0x20);
            }
            goto LAB_00434160;
          }
        }
        iVar4 = 0xe6;
      }
    }
  }
LAB_00434160:
  atidle();
  return iVar4;
}


