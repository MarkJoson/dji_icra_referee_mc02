/* 0042f320 FUN_0042f320 */

uint FUN_0042f320(void)

{
  uint uVar1;
  uint uVar2;
  undefined4 uVar3;
  uint uVar4;
  undefined4 uVar5;
  
  if (DAT_0048a034 != 0) {
    uVar2 = 0;
    if (DAT_0048a034 == 1) {
      uVar1 = RobotState_GetArea();
      uVar3 = sysparam_get_robotid();
      uVar4 = 1 << (uVar1 & 0x1f);
      if (uVar1 < 8) {
        if ((uVar4 & 0x81) == 0) {
          if ((uVar4 & 0x48) == 0) {
            uVar5 = 0;
            if ((uVar4 & 0x12) == 0) goto LAB_0042f4b8;
          }
          else {
            uVar5 = 1;
            uVar3 = 0;
          }
        }
        else {
          uVar5 = 2;
          if (DAT_0048a038 != 2) {
            if (DAT_0048a038 != 1) goto LAB_0042f4b8;
            uVar5 = 1;
          }
        }
        uVar2 = robot_vtm_ch_get(uVar5,uVar3);
      }
    }
    goto LAB_0042f4b8;
  }
  uVar1 = RobotState_GetArea();
  uVar2 = sysparam_get_robotid();
  if (uVar1 < 6) {
    if (uVar1 == 0) goto LAB_0042f3bc;
    if (uVar2 == 6) {
      uVar2 = 0xb;
      goto LAB_0042f4b8;
    }
    if (uVar2 == 0x10) {
      uVar2 = 0xc;
      goto LAB_0042f4b8;
    }
    if ((uVar2 - 1 & 0xff) < 5) goto LAB_0042f4b8;
    uVar1 = uVar2 - 5;
    if (4 < (uVar2 - 0xb & 0xff)) {
      uVar2 = 0;
      goto LAB_0042f4b8;
    }
  }
  else {
    if (uVar1 != 7) {
      uVar2 = 0;
      goto LAB_0042f4b8;
    }
LAB_0042f3bc:
    if (uVar2 == 6) {
      uVar2 = 0x12;
      goto LAB_0042f4b8;
    }
    if (uVar2 == 0x10) {
      uVar2 = 0xe;
      goto LAB_0042f4b8;
    }
    if ((uVar2 - 1 & 0xff) < 5) {
      uVar1 = uVar2 + 0xc;
    }
    else {
      if (4 < (uVar2 - 0xb & 0xff)) {
        uVar2 = 0;
        goto LAB_0042f4b8;
      }
      uVar1 = 0x1e - uVar2;
    }
  }
  uVar2 = uVar1 & 0xff;
LAB_0042f4b8:
  uVar1 = (uint)DAT_0048a030;
  if (DAT_0048a030 == 0xff) {
    uVar1 = uVar2;
  }
  return uVar1;
}


