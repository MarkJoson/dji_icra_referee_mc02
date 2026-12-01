/* 00010f14 FUN_00010f14 */

int FUN_00010f14(int param_1,undefined4 param_2,undefined4 *param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  char *pcVar4;
  undefined4 uVar5;
  uint uVar6;
  int unaff_gp;
  int local_70;
  undefined4 local_6c;
  uint local_68;
  undefined4 local_64;
  uint local_60;
  undefined4 local_5c;
  uint local_58;
  undefined4 local_54 [13];
  uint local_20;
  uint local_1c;
  undefined4 local_18;
  
  uVar5 = *(undefined4 *)(param_1 + 0x70);
  local_18 = param_2;
  iVar1 = _22(uVar5);
  if (iVar1 == 0) {
    printk("DK:: Invalid client \n");
    return -1;
  }
  switch(local_18) {
  case 3:
  case 4:
  case 0xe:
    if ((((uint)(param_3 + 3) | (uint)param_3) & *(uint *)(unaff_gp + 0x18)) != 0) {
      return -0xe;
    }
    iVar1 = 0xc;
    __copy_user(&local_70,param_3);
    if (iVar1 == 0) {
      return -1;
    }
    return -0xe;
  case 5:
    if ((((uint)(param_3 + 0x11) | (uint)param_3) & *(uint *)(unaff_gp + 0x18)) == 0) {
      iVar2 = 0x44;
      __copy_user(&local_70,param_3);
      if (iVar2 == 0) {
        if (local_70 == 0) {
          return -1;
        }
        local_20 = local_58 & 0xffff;
        local_1c = local_58 >> 0x10;
        iVar2 = _8(local_6c,local_68,local_64,local_60,local_5c,local_20,local_1c);
        if (iVar2 == 0) {
          return -1;
        }
        if (*(int *)(iVar2 + 0x10) == 0x10) {
          if (*(int *)(iVar2 + 0x18) == 0) {
            *(undefined4 *)(iVar2 + 0x18) = 0xffffffff;
          }
          iVar1 = _28(iVar2,iVar1 + 0x28,1);
          if (iVar1 != 0) {
            return 0;
          }
          printk("DK::Push Event Failed \n");
        }
        else {
          printk("DK::Event Type %d not supported \n");
        }
        kfree(iVar2);
        return -1;
      }
    }
    break;
  case 6:
    local_70 = 0;
    uVar6 = *(uint *)(unaff_gp + 0x18);
    if (*(short *)(iVar1 + 0x40) != 0) {
      iVar2 = _2(iVar1 + 0x38,1);
      uVar6 = *(uint *)(unaff_gp + 0x18);
      if (iVar2 != 0) {
        iVar2 = _27(iVar1 + 0x38,1);
        local_70 = 1;
        local_6c = *(undefined4 *)(iVar2 + 0x10);
        local_68 = *(uint *)(iVar2 + 0x14);
        local_64 = *(undefined4 *)(iVar2 + 0x18);
        local_60 = *(uint *)(iVar2 + 0x1c);
        local_5c = *(undefined4 *)(iVar2 + 0x20);
        local_58 = *(int *)(iVar2 + 0xc) << 0x10 | *(uint *)(iVar2 + 8);
        iVar1 = 0;
        do {
          iVar3 = iVar1 + 4;
          *(undefined4 *)((int)local_54 + iVar1) = *(undefined4 *)(iVar2 + iVar1 + 0x24);
          iVar1 = iVar3;
        } while (iVar3 != 0x18);
        kfree(iVar2);
        uVar6 = *(uint *)(unaff_gp + 0x18);
      }
    }
    if ((((uint)(param_3 + 0x11) | (uint)param_3) & uVar6) != 0) {
      return 0x44;
    }
    iVar1 = 0x44;
    goto LAB_00011340;
  default:
    printk("DK::Unreconginzed ioctl command %d \n");
    return -1;
  case 9:
    if ((((uint)(param_3 + 5) | (uint)param_3) & *(uint *)(unaff_gp + 0x18)) == 0) {
      iVar1 = 0x14;
      __copy_user(&local_70,param_3);
      if (iVar1 == 0) {
        _12(local_70,local_6c,local_68,&local_60);
        if ((((uint)(param_3 + 5) | (uint)param_3) & *(uint *)(unaff_gp + 0x18)) != 0) {
          return 0x14;
        }
        iVar1 = 0x14;
        goto LAB_00011340;
      }
    }
    pcVar4 = "DK :: Copy_from_user failed\n";
    goto LAB_00011494;
  case 10:
    if ((((uint)(param_3 + 5) | (uint)param_3) & *(uint *)(unaff_gp + 0x18)) == 0) {
      iVar1 = 0x14;
      __copy_user(&local_70,param_3);
      if (iVar1 != 0) goto LAB_00011400;
      iVar1 = __kmalloc(local_68,0xd0);
      if (iVar1 == 0) {
        pcVar4 = "DK::FWR  Unable to allocate memory Failed\n";
      }
      else {
        uVar6 = local_68;
        if (((local_68 | local_60 | local_68 + local_60) & *(uint *)(unaff_gp + 0x18)) == 0) {
          __copy_user(iVar1);
        }
        if (uVar6 != 0) goto LAB_00011400;
        iVar2 = _13(local_70,local_6c,local_68,iVar1);
        if (iVar2 != 0) {
          kfree(iVar1);
          return iVar2;
        }
        kfree(iVar1);
        pcVar4 = "DK:: dk_flash_write Failed\n";
      }
    }
    else {
LAB_00011400:
      pcVar4 = "DK:: Copy_from_user failed\n";
    }
LAB_00011494:
    printk(pcVar4);
    break;
  case 0xc:
    uVar6 = (uint)(param_3 + 3) | (uint)param_3;
    if ((uVar6 & *(uint *)(unaff_gp + 0x18)) != 0) {
      return -0xe;
    }
    iVar1 = 0xc;
    __copy_user(&local_70,param_3);
    if (iVar1 != 0) {
      return -0xe;
    }
    iVar1 = _20(uVar5,local_70,local_6c,&local_68);
    goto LAB_000110a0;
  case 0xd:
    uVar6 = (uint)(param_3 + 3) | (uint)param_3;
    if ((uVar6 & *(uint *)(unaff_gp + 0x18)) != 0) {
      return -0xe;
    }
    iVar1 = 0xc;
    __copy_user(&local_70,param_3);
    if (iVar1 != 0) {
      return -0xe;
    }
    iVar1 = _32(uVar5,local_70,&local_68);
    goto LAB_000110a0;
  case 0xf:
    uVar6 = (uint)(param_3 + 3) | (uint)param_3;
    if ((uVar6 & *(uint *)(unaff_gp + 0x18)) != 0) {
      return -0xe;
    }
    iVar1 = 0xc;
    __copy_user(&local_70,param_3);
    if (iVar1 != 0) {
      return -0xe;
    }
    iVar1 = _18(uVar5,local_70,&local_68);
LAB_000110a0:
    if (iVar1 < 0) {
      return -1;
    }
    iVar1 = 0xc;
    if ((uVar6 & *(uint *)(unaff_gp + 0x18)) != 0) {
      return 0xc;
    }
LAB_00011340:
    __copy_user(param_3,&local_70,iVar1);
    return iVar1;
  case 0x10:
    if ((((uint)(param_3 + 3) | (uint)param_3) & *(uint *)(unaff_gp + 0x18)) == 0) {
      iVar1 = 0xc;
      __copy_user(&local_70,param_3);
      if (iVar1 == 0) {
        iVar1 = _19(uVar5,local_70,local_68);
        return iVar1 >> 0x1f;
      }
    }
    break;
  case 0x1f:
    if ((((uint)(param_3 + 1) | (uint)param_3) & *(uint *)(unaff_gp + 0x18)) == 0) {
      *param_3 = 0x10002;
      return 0;
    }
    break;
  case 0x20:
    iVar1 = _21(uVar5,&local_70);
    if (iVar1 < 0) {
      printk("DK:: get_cli_info failed, cli_id : %d \n",uVar5);
      return 0;
    }
    if ((((uint)(param_3 + 0x14) | (uint)param_3) & *(uint *)(unaff_gp + 0x18)) == 0) {
      __copy_user(param_3,&local_70,0x50);
      return 0;
    }
    return 0;
  }
  return -0xe;
}


