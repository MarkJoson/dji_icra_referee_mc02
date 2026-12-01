/* 8001a648 FUN_8001a648 */

bool FUN_8001a648(undefined4 *param_1,uint param_2)

{
  undefined *puVar1;
  uint uVar2;
  int iVar3;
  int *piVar4;
  undefined4 uVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  code *pcVar9;
  int iVar10;
  int local_60;
  undefined4 local_5c;
  undefined4 local_58;
  int local_54;
  int local_50;
  undefined4 local_4c;
  uint local_48;
  int local_44;
  int local_40;
  undefined4 local_3c;
  uint local_38;
  undefined4 local_34;
  int *local_30;
  uint local_2c;
  
  local_44 = 0;
  local_40 = 0;
  local_3c = 0;
  local_38 = 0;
  local_34 = 0;
  iVar6 = 0;
LAB_8001a6ac:
  local_58 = 0;
  local_60 = 0;
  local_48 = param_2;
  local_5c = FUN_80019430();
  local_54 = 0;
  local_4c = 0;
  local_50 = 0;
  local_58 = local_5c;
  FUN_8001890c(&local_60);
  FUN_800199c0();
  if ((param_2 & 6) != 2) {
    FUN_8001998c(DAT_8002abb4 + -0x6d70,0);
  }
  param_1[2] = 1;
  iVar10 = DAT_8002abbc;
LAB_8001a740:
  pcVar9 = (code *)param_1[3];
LAB_8001a744:
  uVar2 = (*pcVar9)(param_1);
  if (uVar2 == 0xffffffff) {
    iVar10 = -1;
LAB_8001ad0c:
    if (local_50 != 0) {
      FUN_80018730();
      *(undefined4 *)(DAT_8002abb4 + -0x4908) = 0;
    }
    if (local_50 == 0) {
      FUN_80019774(&local_44,&local_60);
      FUN_80019480(&local_60,1);
      uVar5 = local_5c;
      iVar6 = FUN_80019c28(local_5c);
      FUN_8001874c(uVar5,0);
      if (iVar6 != -2) {
        if (iVar6 == -1) {
          *(undefined4 *)(DAT_8002abb4 + -0x4908) = 0;
        }
        goto LAB_8001aed8;
      }
      FUN_80018680(&local_44);
      FUN_8001ccc4(local_44);
      local_44 = 0;
      local_3c = 0;
      iVar6 = 0;
      if (param_1[4] != DAT_8002abbc + -0x793c) goto LAB_8001af2c;
      FUN_8001730c(DAT_8002abb4 + -0x6d68);
    }
    else {
LAB_8001ae4c:
      if (local_50 == 0) {
        iVar8 = param_1[1];
      }
      else {
        FUN_8001ccc4(local_4c);
        FUN_80018680(&local_44);
        iVar8 = param_1[1];
      }
      if (iVar8 == 0) {
        FUN_8001729c(DAT_8002abb4 + -0x6d3c);
      }
      param_1[1] = 1;
      local_34 = 0;
      local_38 = 0;
      *param_1 = 0;
      FUN_8001874c(local_5c,0);
LAB_8001aed8:
      FUN_80018680(&local_44);
      FUN_8001ccc4(local_44);
      local_44 = 0;
      local_3c = 0;
    }
    if ((iVar10 == -1) || ((param_2 & 1) != 0)) {
LAB_8001af2c:
      return iVar6 != 0;
    }
    goto LAB_8001a6ac;
  }
  iVar8 = (int)*(char *)(uVar2 + DAT_8002abb4 + -0x4904);
  if (param_1[1] == 0) {
LAB_8001ae40:
    *(undefined4 *)(DAT_8002abb4 + -0x4908) = 0;
    iVar10 = 1;
    goto LAB_8001ae4c;
  }
  iVar7 = 0;
  if (uVar2 != 10) {
    iVar7 = (*(code *)param_1[4])(param_1);
  }
  if (iVar8 == 0) {
LAB_8001a950:
    FUN_80019330(&local_44,uVar2,local_38);
  }
  else {
    if (iVar8 - 1U < 2) {
      if (local_38 != 0) goto LAB_8001a950;
      if (iVar8 != 2) goto LAB_8001a818;
      iVar3 = FUN_80019774(&local_44,&local_60);
      if (iVar3 != 0) goto LAB_8001ae40;
      if (uVar2 == 10) {
        FUN_80019480(&local_60,1);
        goto LAB_8001a834;
      }
      pcVar9 = (code *)param_1[3];
      goto LAB_8001a744;
    }
LAB_8001a818:
    if (uVar2 == 10) {
LAB_8001a834:
      if ((local_38 == 0) && (local_54 == 0)) {
        iVar10 = 0;
        goto LAB_8001ad0c;
      }
    }
    if (iVar8 == 2) {
      pcVar9 = (code *)param_1[3];
      goto LAB_8001a744;
    }
    if (uVar2 != 0x26) {
      if (0x26 < uVar2) {
        if (uVar2 == 0x3b) {
          FUN_80019774(&local_44,&local_60);
          uVar5 = 1;
          goto LAB_8001ac98;
        }
        if (uVar2 < 0x3c) {
          if (uVar2 == 0x27) {
            local_34 = 1;
            local_30 = &local_44;
            while( true ) {
              iVar8 = (*(code *)param_1[3])(param_1);
              if (iVar8 == -1) goto LAB_8001acb8;
              if (iVar8 == 0x27) break;
              if (param_1[1] == 0) goto LAB_8001ae40;
              FUN_80019264(&local_44,iVar8);
            }
            pcVar9 = (code *)param_1[3];
            goto LAB_8001a744;
          }
        }
        else if (uVar2 == 0x5c) {
          if (iVar7 != -1) {
            FUN_80019330(&local_44,0x5c,local_38);
            uVar2 = (*(code *)param_1[3])(param_1);
            goto LAB_8001a950;
          }
        }
        else if ((uVar2 == 0x7c) && (FUN_80019774(&local_44,&local_60), iVar7 == 0x7c)) {
          (*(code *)param_1[3])(param_1);
          uVar5 = 3;
          goto LAB_8001ac98;
        }
LAB_8001acb8:
        FUN_80018730();
        goto LAB_8001ae40;
      }
      if (uVar2 == 0x23) {
        if ((local_40 != 0) || (local_38 != 0)) goto LAB_8001a950;
        pcVar9 = (code *)param_1[4];
        while (iVar8 = (*pcVar9)(param_1), iVar8 != -1) {
          if (iVar8 == 10) goto LAB_8001a740;
          (*(code *)param_1[3])(param_1);
          pcVar9 = (code *)param_1[4];
        }
        pcVar9 = (code *)param_1[3];
        goto LAB_8001a744;
      }
      if (uVar2 == 0x24) {
        uVar2 = (*(code *)param_1[4])(param_1);
        puVar1 = PTR_DAT_8002ada4;
        if ((PTR_DAT_8002ada4[uVar2 & 0xff] & 3) != 0) {
          FUN_80019264(&local_44,3);
          *(int *)(local_60 + 0xc) = *(int *)(local_60 + 0xc) + 1;
          pcVar9 = (code *)param_1[4];
          do {
            uVar2 = (*pcVar9)(param_1);
            if ((puVar1[uVar2 & 0xff] & 7) == 0) {
              if (uVar2 != 0x5f) goto LAB_8001ab94;
              pcVar9 = (code *)param_1[3];
            }
            else {
              pcVar9 = (code *)param_1[3];
            }
            local_2c = uVar2;
            (*pcVar9)(param_1);
            FUN_80019264(&local_44,local_2c);
            pcVar9 = (code *)param_1[4];
          } while( true );
        }
        if (uVar2 != 0x3f) {
          if (uVar2 != 0x7b) {
            uVar2 = 0x24;
            goto LAB_8001a950;
          }
          FUN_80019264(&local_44,3);
          *(int *)(local_60 + 0xc) = *(int *)(local_60 + 0xc) + 1;
          (*(code *)param_1[3])(param_1);
          while( true ) {
            iVar8 = (*(code *)param_1[3])(param_1);
            if (iVar8 == -1) goto LAB_8001acb8;
            if (iVar8 == 0x7d) break;
            FUN_80019264(&local_44,iVar8);
          }
LAB_8001ab94:
          uVar5 = 3;
          pcVar9 = (code *)(DAT_8002abbc + -0x6d9c);
          piVar4 = &local_44;
          goto LAB_8001ac9c;
        }
        *(int *)(local_60 + 0xc) = *(int *)(local_60 + 0xc) + 1;
        FUN_80019264(&local_44,3);
        FUN_80019264(&local_44,0x24);
        FUN_80019264(&local_44,0x3f);
        FUN_80019264(&local_44,3);
        (*(code *)param_1[3])(param_1);
        goto LAB_8001aca8;
      }
      if (uVar2 != 0x22) goto LAB_8001acb8;
      local_34 = 1;
      local_38 = (uint)(local_38 == 0);
      goto LAB_8001a740;
    }
    FUN_80019774(&local_44,&local_60);
    if (iVar7 != 0x26) goto LAB_8001acb8;
    (*(code *)param_1[3])(param_1);
    uVar5 = 2;
LAB_8001ac98:
    pcVar9 = (code *)(iVar10 + -0x6b80);
    piVar4 = &local_60;
LAB_8001ac9c:
    (*pcVar9)(piVar4,uVar5);
  }
LAB_8001aca8:
  pcVar9 = (code *)param_1[3];
  goto LAB_8001a744;
}


