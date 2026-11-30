/* 00435138 FUN_00435138 */

void FUN_00435138(uint param_1)

{
  int iVar1;
  undefined4 in_stack_00000010;
  char in_stack_00000017;
  undefined2 *puVar2;
  unsigned char __pad16[16]; unsigned char __frame[20];
#define local_18 (*( undefined2 (*)[6] )( __frame + 0 ))
  puVar2 = local_18;
  iVar1 = atcab_get_addr();
  if (iVar1 == 0) {
    if (in_stack_00000017 == ' ') {
      param_1 = param_1 | 0x80;
    }
    atcab_write(param_1,local_18[0],in_stack_00000010,0,puVar2);
  }
  return;
}


