/* 8001b174 FUN_8001b174 */

undefined4 FUN_8001b174(void)

{
  byte bVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  uint uVar5;
  uint uVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  char local_30 [12];
  
  iVar2 = DAT_8002abb4;
  iVar7 = DAT_8002abb4 + -0x4800;
  iVar8 = 0;
  if (*(int *)(DAT_8002abb4 + -0x43d0) != 0) {
    FUN_80017204(6);
    *(undefined4 *)(iVar2 + -0x43d0) = 0;
  }
  iVar9 = 0;
  while( true ) {
    iVar3 = FUN_8001b080(local_30);
    if (iVar3 == 0) {
      FUN_8001b128();
      FUN_8001e5dc(250000);
      return 0xfffffffd;
    }
    iVar8 = iVar8 + 1;
    if (local_30[0] == '\x02') break;
    if (local_30[0] < '\x03') {
      if (local_30[0] == '\x01') {
        *(int *)(iVar2 + -0x43e4) = *(int *)(iVar2 + -0x43e4) + 1;
LAB_8001b2d0:
        iVar8 = FUN_8001b080(DAT_8002abb4 + -0x43f8);
        if ((iVar8 != 0) && (iVar8 = FUN_8001b080(DAT_8002abb4 + -0x43f7), iVar8 != 0)) {
          uVar4 = 0x80;
          if (local_30[0] != '\x01') {
            uVar4 = 0x400;
          }
          *(undefined4 *)(iVar2 + -0x43f0) = uVar4;
          iVar8 = DAT_8002abb4;
          *(int *)(iVar2 + -0x43fc) = DAT_8002abb4 + -0x47fc;
          for (iVar9 = 0; iVar9 < *(int *)(iVar2 + -0x43f0); iVar9 = iVar9 + 1) {
            iVar3 = FUN_8001b080(local_30);
            if (iVar3 == 0) {
              return 0xfffffffd;
            }
            *(char *)(iVar7 + iVar9 + 4) = local_30[0];
          }
          iVar9 = FUN_8001b080(DAT_8002abb4 + -0x43f6);
          if (iVar9 != 0) {
            if (*(int *)(iVar2 + -0x43d8) == 0) {
              bVar1 = *(byte *)(iVar2 + -0x43f7);
            }
            else {
              iVar9 = FUN_8001b080(DAT_8002abb4 + -0x43f5);
              if (iVar9 == 0) {
                return 0xfffffffd;
              }
              bVar1 = *(byte *)(iVar2 + -0x43f7);
            }
            if ((bVar1 ^ *(byte *)(iVar2 + -0x43f8)) != 0xff) {
              FUN_8001b128();
              return 0xfffffffa;
            }
            uVar6 = 0;
            if (*(int *)(iVar2 + -0x43d8) == 0) {
              for (iVar8 = 0; iVar8 < *(int *)(iVar2 + -0x43f0); iVar8 = iVar8 + 1) {
                uVar6 = uVar6 + *(byte *)(iVar7 + iVar8 + 4) & 0xffff;
              }
              uVar5 = (uint)*(byte *)(iVar2 + -0x43f6);
              uVar6 = uVar6 & 0xff;
            }
            else {
              uVar5 = FUN_8001bd40(iVar8 + -0x47fc,*(undefined4 *)(iVar2 + -0x43f0));
              uVar6 = (uint)*(ushort *)(iVar2 + -0x43f6);
            }
            if (uVar5 == uVar6) {
              return 0;
            }
            return 0xfffffff9;
          }
        }
        return 0xfffffffd;
      }
    }
    else if (local_30[0] == '\x04') {
      if (iVar8 == 1) {
        FUN_80017204(6);
        return 0xfffffffc;
      }
    }
    else if (local_30[0] == '\x18') {
      *(int *)(iVar2 + -0x43dc) = *(int *)(iVar2 + -0x43dc) + 1;
      iVar9 = iVar9 + 1;
      if (iVar9 == 3) {
        return 0xfffffffb;
      }
    }
  }
  *(int *)(iVar2 + -0x43e0) = *(int *)(iVar2 + -0x43e0) + 1;
  goto LAB_8001b2d0;
}


