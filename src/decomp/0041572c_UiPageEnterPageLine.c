/* 0041572c UiPageEnterPageLine */

undefined4 UiPageEnterPageLine(char *param_1,byte param_2,char param_3)

{
  uint *puVar1;
  undefined4 *puVar2;
  int iVar3;
  undefined4 *puVar4;
  int iVar5;
  code *pcVar6;
  unsigned char __pad16[16]; unsigned char __frame[220];
#define local_f0 (*( undefined4 (*)[53] )( __frame + 0 ))
  iVar3 = strcmp(param_1,"None");
  if (iVar3 == 0) {
    puVar4 = DAT_0048aec4;
    if (DAT_0048aec4 != (undefined4 *)0x0) {
LAB_0041583c:
      puVar2 = DAT_0048aec4;
      if (*(byte *)((int)puVar4 + 5) + 1 < (uint)param_2) {
        return 0xfffffffe;
      }
      puVar1 = DAT_0048aec4 + 2;
      *(byte *)(DAT_0048aec4 + 1) = param_2;
      puVar2[2] = *puVar1 | 1;
      if (param_3 == '\x01') {
        pcVar6 = (code *)puVar2[0x67];
      }
      else {
        if (param_3 != '\0') {
          return 0xffffffff;
        }
        pcVar6 = (code *)puVar2[0x66];
      }
      if (pcVar6 == (code *)0x0) {
        return 0xfffffffd;
      }
      (*pcVar6)();
      return 0;
    }
  }
  else {
    UiPageResumeMain();
    local_f0[0] = 0;
    if (DAT_0048aec0 != (undefined4 *)0x0) {
      puVar4 = DAT_0048aec0;
      if (param_1 == (char *)0x0) {
        return 0xffffffff;
      }
      while( true ) {
        iVar3 = strcmp((char *)*puVar4,param_1);
        iVar5 = 0;
        if (iVar3 == 0) break;
        for (; iVar5 <= (int)(uint)*(byte *)((int)puVar4 + 5);
            iVar5 = (iVar5 + 1) * 0x1000000 >> 0x18) {
          if (puVar4[iVar5 + 0x25] != 0) {
            FUN_00415120(local_f0);
          }
          if (puVar4[iVar5 + 0x45] != 0) {
            FUN_00415120(local_f0);
          }
        }
        puVar4 = (undefined4 *)FUN_00415164(local_f0);
        if (puVar4 == (undefined4 *)0x0) {
          return 0xffffffff;
        }
      }
      if (puVar4 == (undefined4 *)0x0) {
        return 0xffffffff;
      }
      UiPageSetCurrent(puVar4);
      goto LAB_0041583c;
    }
  }
  return 0xffffffff;
}


