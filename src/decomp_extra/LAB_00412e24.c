/* LAB_00412e24 */

void game_control_robot_handle(undefined4 param_1,int param_2)

{
  undefined1 uVar1;
  undefined1 uVar2;
  ushort uVar3;
  ushort uVar4;
  int iVar5;
  undefined4 uVar6;
  uint uVar7;
  undefined4 uVar8;
  uint uVar9;
  
  uVar3 = *(ushort *)(param_2 + 0xf);
  *(char *)(param_2 + 0xf) = (char)uVar3;
  uVar4 = *(ushort *)(param_2 + 0x11);
  uVar9 = (uint)(uVar4 >> 8) | (uVar4 & 0xff) << 8;
  *(char *)(param_2 + 0x10) = (char)(uVar3 >> 8);
  *(char *)(param_2 + 0x11) = (char)uVar4;
  *(char *)(param_2 + 0x12) = (char)(uVar4 >> 8);
  switch(uVar3 >> 8 | uVar3 << 8) {
  case 1:
    if (uVar9 * 1000 == 0) {
      GameState_ClearLightEffectBits();
      return;
    }
    GameState_SetLightEffectBits(0x400000);
    stimer_set_period_ms(g_game_find_robot_timer,uVar9 * 1000);
    uVar6 = g_game_find_robot_timer;
    goto LAB_00412f40;
  case 2:
    uVar6 = 0;
    if (uVar9 != 0) {
      uVar6 = 0;
      uVar8 = 1;
      if (uVar9 != 0xffff) {
        power_mgr_config(0,1);
        stimer_set_period_ms(g_game_chassis_power_off_timer,uVar9);
        uVar6 = g_game_chassis_power_off_timer;
        goto LAB_00412f40;
      }
      goto LAB_00412f64;
    }
    break;
  case 3:
    if (uVar9 != 0) {
      uVar6 = 1;
      uVar8 = 1;
      if (uVar9 == 0xffff) goto LAB_00412f64;
      power_mgr_config(1,1);
      stimer_set_period_ms(g_game_gimbal_power_off_timer,uVar9);
      uVar6 = g_game_gimbal_power_off_timer;
      goto LAB_00412f40;
    }
    uVar6 = 1;
    break;
  case 4:
    uVar6 = 2;
    if (uVar9 != 0) {
      uVar6 = 2;
      uVar8 = 1;
      if (uVar9 == 0xffff) goto LAB_00412f64;
      power_mgr_config(2,1);
      stimer_set_period_ms(g_game_shooter_power_off_timer,uVar9);
      uVar6 = g_game_shooter_power_off_timer;
      goto LAB_00412f40;
    }
    break;
  case 5:
    GameState_SetLightEffectBits(0x1000000);
    light_manager_set_revive_progress(*(undefined2 *)(param_2 + 0x11));
    return;
  case 6:
    enter_kick_out_mode();
    GameState_SetLightEffectBits(0x2000000);
    if (uVar9 == 0xffff) {
      return;
    }
    stimer_set_period_ms(g_game_kick_out_timer,uVar9 * 1000);
    uVar6 = g_game_kick_out_timer;
LAB_00412f40:
    stimer_reset(uVar6);
    return;
  case 7:
    if (uVar9 == 0) {
      iVar5 = RobotCfgTab_GetPowerLimit();
      uVar1 = *(undefined1 *)(iVar5 + 2);
      uVar2 = *(undefined1 *)(iVar5 + 3);
    }
    else {
      iVar5 = RobotCfgTab_GetPowerLimit();
      uVar1 = *(undefined1 *)(iVar5 + 4);
      uVar2 = *(undefined1 *)(iVar5 + 5);
    }
    uVar6 = __floatsisf((int)CONCAT11(uVar1,uVar2));
    PowerSetL2PowerBuffer(uVar6);
    return;
  case 8:
    uVar7 = sysparam_get_fun_mask();
    if (uVar9 == 0) {
      if ((uVar7 & 8) == 0) goto LAB_004130dc;
    }
    else if ((uVar7 & 8) != 0) goto LAB_004130dc;
    sysparam_set_fun_mask(uVar7 ^ 8);
    sysparam_save();
LAB_004130dc:
    RobotCfgTab_SetValid(0);
    return;
  default:
    return;
  }
  uVar8 = 2;
LAB_00412f64:
  power_mgr_config(uVar6,uVar8);
  return;
}


