/* 004231f4 FUN_004231f4 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_004231f4(void)

{
  int iVar1;
  undefined4 uVar2;
  undefined1 auStack_30 [28];
  
  iVar1 = sysparam_get_robottype();
  iVar1 = (uint)(iVar1 == 5) << 1;
  if (DAT_0049166c < 2) {
    if ((DAT_00491674 & 2) != 0) {
      protocol_sendcfg_receiver(auStack_30,3,0,0);
      FUN_004222e4(auStack_30,_DAT_004913c0,1);
    }
    if ((DAT_00491674 & 8) != 0) {
      protocol_sendcfg_receiver(auStack_30,3,1,1);
      uVar2 = _DAT_004913c0;
LAB_004232a0:
      FUN_004222e4(auStack_30,uVar2,1);
    }
  }
  else {
    if (3 < DAT_0049166c) {
      if (DAT_0049166c < 6) {
        if ((DAT_00491674 & 2) != 0) {
          protocol_sendcfg_receiver(auStack_30,3,0,0);
          FUN_004222e4(auStack_30,DAT_004913c4,iVar1);
          DAT_00491674 = DAT_00491674 & 0xfffd;
          stimer_stop(DAT_004913c8);
        }
        if ((DAT_00491674 & 8) != 0) {
          protocol_sendcfg_receiver(auStack_30,3,1,1);
          FUN_004222e4(auStack_30,DAT_004913c4,iVar1);
          DAT_00491674 = DAT_00491674 & 0xfff7;
          stimer_stop(DAT_004913cc);
        }
        if ((DAT_00491674 & 0x20) != 0) {
          protocol_sendcfg_receiver(auStack_30,3,0,2);
          FUN_004222e4(auStack_30,DAT_004913c4,iVar1);
          DAT_00491674 = DAT_00491674 & 0xffdf;
          stimer_stop(DAT_004913d0);
        }
      }
      goto LAB_0042347c;
    }
    if ((DAT_00491674 & 2) != 0) {
      protocol_sendcfg_receiver(auStack_30,3,0,0);
      FUN_004222e4(auStack_30,DAT_004913c4,1);
    }
    if ((DAT_00491674 & 8) != 0) {
      protocol_sendcfg_receiver(auStack_30,3,1,1);
      uVar2 = DAT_004913c4;
      goto LAB_004232a0;
    }
  }
  if ((DAT_00491674 & 0x20) != 0) {
    protocol_sendcfg_receiver(auStack_30,3,0,2);
    FUN_004222e4(auStack_30,_DAT_004913c0,1);
  }
LAB_0042347c:
  DAT_0049166c = DAT_0049166c + 1;
  if (DAT_0049166c == -1) {
    DAT_0049166c = 1;
  }
  return;
}


