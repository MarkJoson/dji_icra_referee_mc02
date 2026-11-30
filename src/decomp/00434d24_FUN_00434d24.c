/* 00434d24 FUN_00434d24 */

int FUN_00434d24(byte param_1)

{
  int iVar1;
  undefined4 uVar2;
  void *in_stack_00000010;
  byte in_stack_00000017;
  undefined1 uStack_a0;
  unsigned char __pad16[16]; unsigned char __frame[383];
#define local_9f (*( undefined1 * )( __frame + 0 ))
#define local_9d (*( byte * )( __frame + 2 ))
#define local_9c (*( undefined2 * )( __frame + 3 ))
#define local_16 (*( ushort * )( __frame + 137 ))
#define local_14 (*( undefined2 * )( __frame + 139 ))

  undefined1 uStack_9a;
  undefined1 auStack_99 [131];

  iVar1 = atcab_get_addr();
  if (iVar1 == 0) {
    local_9d = param_1;
    if (in_stack_00000017 == 0x20) {
      local_9d = param_1 | 0x80;
    }
    local_9c = local_14;
    iVar1 = atRead(&uStack_a0);
    if (iVar1 == 0) {
      uVar2 = atGetExecTime(0xf);
      iVar1 = atwake();
      if ((iVar1 == 0) && (iVar1 = atsend(&uStack_a0,local_9f), iVar1 == 0)) {
        atca_delay_ms(uVar2);
        iVar1 = atreceive(&uStack_9a,local_16);
        if (iVar1 == 0) {
          if (local_16 < 4) {
            iVar1 = (local_16 == 0) + 0xe6;
          }
          else {
            iVar1 = isATCAError(&uStack_9a);
            if (iVar1 == 0) {
              memcpy(in_stack_00000010,auStack_99,(uint)in_stack_00000017);
            }
          }
        }
      }
    }
  }
  atidle();
  return iVar1;
}


