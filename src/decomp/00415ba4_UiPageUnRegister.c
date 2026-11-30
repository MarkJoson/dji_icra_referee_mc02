/* 00415ba4 UiPageUnRegister */

/* WARNING: Type propagation algorithm not settling */

undefined4 UiPageUnRegister(char *param_1,char *param_2)

{
  byte bVar1;
  char *pcVar2;
  int iVar3;
  char *pcVar4;
  int iVar5;
  uint uVar6;
  uint uVar7;
  unsigned char __pad16[16]; unsigned char __frame[216];
#define local_e8 (*( undefined4 (*)[52] )( __frame + 0 ))
  local_e8[0] = 0;
  pcVar4 = DAT_0048aec0;
  pcVar2 = param_1;
  if (DAT_0048aec0 != (char *)0x0) {
    while (pcVar2 != (char *)0x0) {
      while( true ) {
        iVar3 = strcmp(*(char **)pcVar4,param_1);
        iVar5 = 0;
        if (iVar3 != 0) break;
        bVar1 = pcVar4[5];
        uVar7 = (uint)bVar1;
        for (uVar6 = 0; (int)uVar6 < (int)uVar7; uVar6 = (int)((uVar6 + 1) * 0x1000000) >> 0x18) {
          iVar3 = strcmp(*(char **)(pcVar4 + (uVar6 + 5) * 4),param_2);
          if (iVar3 == 0) {
            for (; ((int)uVar6 < (int)uVar7 && ((int)(uVar6 + 2) < 0x20));
                uVar6 = (int)((uVar6 + 1) * 0x1000000) >> 0x18) {
              *(undefined4 *)(pcVar4 + (uVar6 + 5) * 4) = *(undefined4 *)(pcVar4 + (uVar6 + 6) * 4);
              *(undefined4 *)(pcVar4 + (uVar6 + 0x26) * 4) =
                   *(undefined4 *)(pcVar4 + (uVar6 + 0x27) * 4);
              *(undefined4 *)(pcVar4 + (uVar6 + 0x46) * 4) =
                   *(undefined4 *)(pcVar4 + (uVar6 + 0x47) * 4);
            }
            pcVar4[5] = bVar1 - 1;
            return 0;
          }
        }
        if (uVar6 == uVar7) {
          return 0;
        }
      }
      for (; iVar5 <= (int)(uint)(byte)pcVar4[5]; iVar5 = (iVar5 + 1) * 0x1000000 >> 0x18) {
        if (*(int_u *)(pcVar4 + (iVar5 + 0x25) * 4) != 0) {
          FUN_00415120(local_e8);
        }
        if (*(int_u *)(pcVar4 + (iVar5 + 0x45) * 4) != 0) {
          FUN_00415120(local_e8);
        }
      }
      pcVar4 = (char *)FUN_00415164(local_e8);
      pcVar2 = pcVar4;
    }
  }
  return 1;
}


