/* 00436ca4 atcab_updateextra */

int atcab_updateextra(undefined1 param_1,undefined2 param_2)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  undefined1 uStack_a0;
  unsigned char __pad16[16]; unsigned char __frame[383];
#define local_9f (*( undefined1 * )( __frame + 0 ))
#define local_9d (*( undefined1 * )( __frame + 2 ))
#define local_9c (*( undefined2 * )( __frame + 3 ))
#define local_16 (*( ushort * )( __frame + 137 ))

  undefined1 auStack_9a [132];

  memset(&uStack_a0,0,0x8c);
  local_9d = param_1;
  local_9c = param_2;
  iVar1 = atUpdateExtra(&uStack_a0);
  if (iVar1 == 0) {
    uVar2 = atGetExecTime(0x12);
    iVar3 = atwake();
    if ((iVar3 == 0) && (iVar1 = atsend(&uStack_a0,local_9f), iVar1 == 0)) {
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


