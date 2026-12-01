/* 000122c0 _14 */

undefined4 _14(undefined4 param_1,int param_2)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  char *pcVar4;
  undefined4 uVar5;
  int *piVar6;
  undefined4 local_38;
  undefined1 local_34 [4];
  undefined1 auStack_30 [4];
  undefined1 auStack_2c [4];
  undefined1 auStack_28 [4];
  uint local_24 [2];
  
  uVar5 = *(undefined4 *)(param_2 + 0x24);
  _6(uVar5,0x24,0);
  _5(uVar5,0xc0,local_24);
  if (local_24[0] == 0) {
    _5(uVar5,0x1c,local_24);
  }
  _5(uVar5,0xc4,&local_38);
  _5(uVar5,200,local_34);
  _5(uVar5,0xcc,auStack_30);
  _5(uVar5,0xd0,auStack_2c);
  _5(uVar5,0xd4,auStack_28);
  uVar5 = 0;
  if (*(int *)(param_2 + 0x20) != 0) {
    for (piVar6 = *(int **)(param_2 + 0x28); uVar5 = 1, piVar6 != (int *)0x0;
        piVar6 = (int *)*piVar6) {
      if (piVar6[4] == 0x10) {
        if ((local_24[0] & piVar6[6]) != 0) {
          piVar6[9] = local_24[0];
          iVar3 = 0;
          do {
            iVar1 = iVar3 + 4;
            *(undefined4 *)((int)piVar6 + iVar3 + 0x28) = *(undefined4 *)(local_34 + iVar3 + -4);
            iVar3 = iVar1;
          } while (iVar1 != 0x14);
          if (piVar6[5] == 0) {
            iVar3 = _30(piVar6,param_2 + 0x28,0);
            if (iVar3 == 0) {
              pcVar4 = "DK::Unable to remove event from ISR queue \n";
              goto LAB_00012418;
            }
            piVar2 = piVar6;
          }
          else {
            piVar2 = (int *)_7(piVar6);
            if (piVar2 == (int *)0x0) {
              pcVar4 = "DK::Unable to copy event in interrupt\n";
              goto LAB_00012418;
            }
          }
          iVar3 = _28(piVar2,param_2 + 0x38,0);
          if (iVar3 == 0) {
            pcVar4 = "DK::Unable to push event onto triggered queue\n";
LAB_00012418:
            printk(pcVar4);
            return 1;
          }
        }
      }
      else {
        printk("DK::Ilegal event type found in ISR event queue!\n");
      }
    }
  }
  return uVar5;
}


