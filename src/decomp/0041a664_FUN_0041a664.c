/* 0041a664 FUN_0041a664 */

/* WARNING: Removing unreachable block (ram,0x0041a9a8) */

void FUN_0041a664(int param_1)

{
  int iVar1;
  undefined4 uVar2;
  uint uVar3;
  int iVar4;
  undefined4 uVar5;
  char *param0;
  undefined4 *local_30 [2];
  
  CommonUiRefresh();
  iVar1 = UiPageGetEvent(param_1,4);
  if (iVar1 == 0) {
    return;
  }
  oled_clear(0);
  if (*(byte *)(param_1 + 4) < 2) {
    uVar2 = GameState_GetMaxHP();
    GameState_SetCurHP(uVar2);
    UiTips(param_1,TIPS_RESET_HP_SUCCESS,1000,1);
    goto LAB_0041ab08;
  }
  UiPageDynamicInit(local_30,10,0);
  if (local_30[0] == (undefined4 *)0x0) {
    return;
  }
  *local_30[0] = *(undefined4 *)(param_1 + (*(byte *)(param_1 + 4) + 3) * 4 + 4);
  switch(*(char *)(param_1 + 4) + -2) {
  case '\0':
    local_30[0][0x65] = FUN_0041aed4;
    iVar4 = 0;
    iVar1 = 0;
    do {
      if (*(int_u *)((int)&DAT_00446a48 + iVar1) < 1) {
        sprintf((char *)local_30[0][iVar4 + 5],"%s:  Unlimit",LINE_NAME_MAX_HP_PREFIX);
      }
      else {
        sprintf((char *)local_30[0][iVar4 + 5],"%s:  %d",LINE_NAME_MAX_HP_PREFIX,
                *(int_u *)((int)&DAT_00446a48 + iVar1));
      }
      iVar4 = iVar4 + 1;
      iVar1 = iVar4 * 4;
    } while (iVar4 != 9);
    iVar1 = 9;
    break;
  case '\x01':
    local_30[0][0x65] = FUN_0041ae0c;
    iVar4 = 0;
    iVar1 = 0;
    do {
      if (*(short_u *)((int)&DAT_00446a38 + iVar1) < 1) {
        sprintf((char *)local_30[0][iVar4 + 5],"%s:  Unlimit",LINE_NAME_MAX_POWER_PREFIX);
      }
      else {
        sprintf((char *)local_30[0][iVar4 + 5],"%s:  %d",LINE_NAME_MAX_POWER_PREFIX,
                (int)*(short_u *)((int)&DAT_00446a38 + iVar1));
      }
      iVar4 = iVar4 + 1;
      iVar1 = iVar4 * 2;
    } while (iVar4 != 7);
    iVar1 = 7;
    break;
  case '\x02':
    local_30[0][0x65] = FUN_0041ad6c;
    iVar4 = 0;
    iVar1 = 0;
    do {
      if (*(short_u *)((int)&DAT_00446a2c + iVar1) < 1) {
        sprintf((char *)local_30[0][iVar4 + 5],"%s: Unlimit",LINE_NAME_MAX_SPEED0_PREFIX);
      }
      else {
        sprintf((char *)local_30[0][iVar4 + 5],"%s: %d",LINE_NAME_MAX_SPEED0_PREFIX,
                (int)*(short_u *)((int)&DAT_00446a2c + iVar1));
      }
      iVar4 = iVar4 + 1;
      iVar1 = iVar4 * 2;
    } while (iVar4 != 5);
    iVar1 = 5;
    break;
  case '\x03':
    local_30[0][0x65] = FUN_0041acd8;
    uVar2 = DAT_004472d0;
    iVar4 = 0;
    iVar1 = 0;
    do {
      uVar5 = *(undefined4 *)((int)&DAT_00446a18 + iVar1);
      iVar1 = __lesf2(uVar5,0);
      if (iVar1 < 1) {
        sprintf((char *)local_30[0][iVar4 + 5],"%s: Unlimit",LINE_NAME_MAX_SPEED1_PREFIX);
      }
      else {
        param0 = (char *)local_30[0][iVar4 + 5];
        iVar1 = __fixunssfsi(uVar5);
        uVar5 = __mulsf3(uVar5,uVar2);
        uVar3 = __fixunssfsi(uVar5);
        sprintf(param0,"%s: %d.%d",LINE_NAME_MAX_SPEED1_PREFIX,iVar1,uVar3 % 10);
      }
      iVar4 = iVar4 + 1;
      iVar1 = iVar4 * 4;
    } while (iVar4 != 5);
    iVar1 = 5;
    break;
  case '\x04':
    local_30[0][0x65] = FUN_0041ac0c;
    iVar4 = 0;
    iVar1 = 0;
    do {
      if (*(short_u *)((int)&DAT_00446a0c + iVar1) < 1) {
        sprintf((char *)local_30[0][iVar4 + 5],"%s: Unlimit",LINE_NAME_MAX_HEAT0_PREFIX);
      }
      else {
        sprintf((char *)local_30[0][iVar4 + 5],"%s: %d",LINE_NAME_MAX_HEAT0_PREFIX,
                (int)*(short_u *)((int)&DAT_00446a0c + iVar1));
      }
      iVar4 = iVar4 + 1;
      iVar1 = iVar4 * 2;
    } while (iVar4 != 6);
    iVar1 = 6;
    break;
  case '\x05':
    local_30[0][0x65] = FUN_0041ab40;
    iVar1 = 0;
    iVar4 = 0;
    do {
      if (*(short_u *)((int)&DAT_00446a04 + iVar4) < 1) {
        sprintf((char *)local_30[0][iVar1 + 5],"%s: Unlimit",LINE_NAME_MAX_HEAT1_PREFIX);
      }
      else {
        sprintf((char *)local_30[0][iVar1 + 5],"%s: %d",LINE_NAME_MAX_HEAT1_PREFIX,
                (int)*(short_u *)((int)&DAT_00446a04 + iVar4));
      }
      iVar1 = iVar1 + 1;
      iVar4 = iVar1 * 2;
    } while (iVar1 != 4);
    break;
  default:
    goto switchD_0041a764_default;
  }
  *(char *)((int)local_30[0] + 5) = (char)iVar1;
  *(undefined1 *)(local_30[0] + 1) = 1;
switchD_0041a764_default:
  CommonUiRefresh(local_30[0]);
LAB_0041ab08:
  UiPageCleanEvent(param_1,4);
  return;
}


