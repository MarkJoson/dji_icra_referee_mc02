/* 0042e990 FUN_0042e990 */

undefined1 FUN_0042e990(void)

{
  int iVar1;
  undefined1 uVar2;
  unsigned char __pad16[16]; unsigned char __frame[20];
#define local_10 (*( undefined1 (*)[12] )( __frame + 0 ))
  local_10[0] = 0;
  iVar1 = atcab_is_locked(1,local_10);
  uVar2 = 0;
  if (iVar1 == 0) {
    uVar2 = local_10[0];
  }
  return uVar2;
}


