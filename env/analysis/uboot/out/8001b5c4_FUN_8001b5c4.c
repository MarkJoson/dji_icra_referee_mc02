/* 8001b5c4 FUN_8001b5c4 */

undefined4 FUN_8001b5c4(int param_1,int *param_2)

{
  int iVar1;
  char *pcVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  undefined1 auStack_30 [8];
  
  iVar1 = DAT_8002abb4;
  *(undefined1 **)(DAT_8002abb4 + -0x4800) = auStack_30;
  *(undefined4 *)(iVar1 + -0x43f0) = 0;
  *(undefined4 *)(iVar1 + -0x43d8) = 1;
  *(undefined4 *)(iVar1 + -0x43d4) = 0;
  *(undefined4 *)(iVar1 + -0x43d0) = 0;
  *(undefined4 *)(iVar1 + -0x43ec) = *(undefined4 *)(param_1 + 4);
  *(undefined4 *)(iVar1 + -0x43e8) = 0;
  *(undefined4 *)(iVar1 + -0x43e4) = 0;
  *(undefined4 *)(iVar1 + -0x43e0) = 0;
  *(undefined4 *)(iVar1 + -0x43dc) = 0;
  *(undefined4 *)(iVar1 + -0x43c8) = 0;
  *(undefined4 *)(iVar1 + -0x43cc) = 0;
  FUN_80017204(0x43);
  if (*(int *)(iVar1 + -0x43ec) == 1) {
    *(undefined1 *)(iVar1 + -0x43f4) = 1;
LAB_8001b724:
    uVar3 = 0;
  }
  else {
    iVar5 = 0x15;
    iVar6 = 10;
    iVar4 = 0;
    do {
      while( true ) {
        iVar5 = iVar5 + -1;
        if (iVar5 == 0) goto LAB_8001b778;
        iVar4 = FUN_8001b174();
        if (iVar4 == 0) {
          if (*(char *)(iVar1 + -0x43f8) == '\0') {
            pcVar2 = *(char **)(iVar1 + -0x43fc);
            while( true ) {
              *(char **)(iVar1 + -0x43fc) = pcVar2 + 1;
              if (*pcVar2 == '\0') break;
              pcVar2 = *(char **)(iVar1 + -0x43fc);
            }
            FUN_8001b498(pcVar2 + 1,DAT_8002abb4 + -0x43cc,0,DAT_8002abb4 + -0x6848);
            *(undefined4 *)(iVar1 + -0x43d0) = 1;
          }
          *(undefined1 *)(iVar1 + -0x43f4) = 1;
          *(undefined4 *)(iVar1 + -0x43f0) = 0;
          goto LAB_8001b724;
        }
        if (iVar4 != -3) break;
        iVar6 = iVar6 + -1;
        if (iVar6 < 1) {
          *(undefined4 *)(iVar1 + -0x43d8) = 0;
        }
        FUN_8001e5dc(500000);
        uVar3 = 0x43;
        if (*(int *)(iVar1 + -0x43d8) == 0) {
          uVar3 = 0x15;
        }
        FUN_80017204(uVar3);
        *(int *)(iVar1 + -0x43e8) = *(int *)(iVar1 + -0x43e8) + 1;
      }
    } while (iVar4 != -5);
LAB_8001b778:
    *param_2 = iVar4;
    uVar3 = 0xffffffff;
  }
  return uVar3;
}


