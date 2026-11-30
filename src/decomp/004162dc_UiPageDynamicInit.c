/* 004162dc UiPageDynamicInit */

void UiPageDynamicInit(undefined4 *param_1,uint param_2,undefined4 param_3)

{
  void *__s;
  int iVar1;
  int iVar2;
  
  *param_1 = 0;
  __s = (void *)heap_malloc(0x1b8);
  if (__s != (void *)0x0) {
    iVar1 = heap_malloc((param_2 & 0xff) * 0x16);
    if (iVar1 == 0) {
      heap_free();
      return;
    }
    memset(__s,0,0x1b8);
    UiPageDeInit(__s);
    *(code **)((int)__s + 0x1a4) = CommonDynamicShortPressEsc;
    *(code **)((int)__s + 0x1a0) = CommonDynamicLongPressEsc;
    for (iVar2 = 0; iVar2 < (int)(param_2 & 0xff); iVar2 = iVar2 + 1) {
      *(int_u *)((int)__s + iVar2 * 4 + 0x14) = iVar1;
      iVar1 = iVar1 + 0x16;
    }
    *(undefined4 *)((int)__s + 0x10) = param_3;
    *(void **)((int)__s + 0xc) = DAT_0048aec4;
    DAT_0048aec4 = __s;
    *(uint *)((int)__s + 8) = *(uint *)((int)__s + 8) | 0x11;
    *param_1 = __s;
  }
  return;
}


