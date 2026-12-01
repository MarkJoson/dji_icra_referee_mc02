/* 00010164 FUN_00010164 */

undefined4 FUN_00010164(void)

{
  char cVar2;
  byte *pbVar1;
  uint uVar3;
  uint uVar4;
  int iVar5;
  char *pcVar6;
  uint unaff_s1;
  undefined1 local_20 [4];
  uint local_1c;
  undefined1 local_18 [12];
  
  if (DAT_00010c80 != 0) {
    if (DAT_00010c80 < 3) {
      printk("***case IR_RCV_PAUSE***\n");
      return 0;
    }
    printk("###Unknown Reiceive Status!!###\n");
    return 1;
  }
  cVar2 = gpio_get_value(DAT_00010c3c);
  iVar5 = DAT_00010c84;
  if (DAT_00010c84 == 0) {
    if (cVar2 == '\0') {
      DAT_00010bf8 = 0;
      DAT_00010c84 = 1;
      DAT_00010c48 = 0;
      DAT_00010c4c = 140000;
      memset(&DAT_00010bb4,0,0x43);
      DAT_00010bb2 = 0;
      DAT_00010bb1 = '\x01';
      DAT_00010bb0 = 0;
    }
  }
  else if (DAT_00010c84 == 1) {
    if (DAT_00010bf8 == 1) {
      DAT_00010bb0 = DAT_00010bb0 + 1;
      if (DAT_00010bb1 != cVar2) {
        uVar3 = (uint)DAT_00010bb2;
        DAT_00010bb2 = DAT_00010bb2 + 1;
        DAT_00010bb1 = cVar2;
        (&DAT_00010bb4)[uVar3] = DAT_00010bb0;
        DAT_00010bb0 = 0;
      }
      if (DAT_00010bb2 < 0x43) goto LAB_00010424;
      DAT_00010c4c = 8000000;
      DAT_00010c48 = 0;
      DAT_00010c84 = 0;
      pbVar1 = &DAT_00010bb8;
      do {
        uVar3 = (uint)pbVar1[-1];
        uVar4 = (uint)*pbVar1;
        if (4 < uVar3 - 1) {
          pcVar6 = "***Decode nec bit error 2! pulse_time:%d***\n";
LAB_000103a8:
          printk(pcVar6,uVar3);
          goto LAB_00010424;
        }
        if (uVar4 - 1 < 5) {
          iVar5 = 0;
        }
        else {
          if (4 < uVar4 - 7) {
            pcVar6 = "***Decode nec bit error 1! space_time:%d***\n";
            uVar3 = uVar4;
            goto LAB_000103a8;
          }
          iVar5 = 1;
        }
        pbVar1 = pbVar1 + 2;
        unaff_s1 = iVar5 << 0x1f | unaff_s1 >> 1;
      } while (pbVar1 != (byte *)&DAT_00010bf8);
      if (unaff_s1 == 0) goto LAB_00010424;
      local_20[0] = 1;
      local_1c = unaff_s1;
    }
    else {
      if (DAT_00010bf8 == 0) {
        uVar3 = (uint)DAT_00010bb0;
        DAT_00010bb0 = DAT_00010bb0 + 1;
        if (DAT_00010bb1 != cVar2) {
          DAT_00010bb1 = cVar2;
          (&DAT_00010bb4)[DAT_00010bb2] = DAT_00010bb0;
          if (DAT_00010bb2 == 2) {
            if (uVar3 - 0x15 < 5) {
              DAT_00010bf8 = iVar5;
            }
            else if (uVar3 - 9 < 5) {
              DAT_00010bf8 = 2;
            }
            else {
              DAT_00010c84 = 0;
              DAT_00010c48 = 0;
              DAT_00010c4c = 8000000;
            }
          }
          DAT_00010bb2 = DAT_00010bb2 + 1;
          DAT_00010bb0 = 0;
        }
        goto LAB_00010424;
      }
      if (DAT_00010bf8 != 2) goto LAB_00010424;
      local_1c = 0;
      local_20[0] = 2;
    }
    DAT_00010c84 = 0;
    DAT_00010c4c = 8000000;
    DAT_00010c48 = 0;
    if (DAT_00010c90 < (uint)(DAT_00010c88 - DAT_00010c8c)) {
      __kfifo_out(&DAT_00010c88,0,8);
    }
    __kfifo_in(&DAT_00010c88,local_20,8);
  }
LAB_00010424:
  (**(code **)(DAT_00010c74 + 0x20))(local_18);
  hrtimer_forward(&DAT_00010c50);
  return 1;
}


