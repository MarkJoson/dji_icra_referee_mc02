/* 00421e38 hp_calc_apply_damage_cb (was FUN_00421e38) */
/* event_id: unused; payload: armor hit; health_cfg: per-armor damage table */

void hp_calc_apply_damage_cb(undefined4 event_id,int payload) __asm__("FUN_00421e38");
void hp_calc_apply_damage_cb(undefined4 event_id,int payload)

{
  int cur_hp;
  int health_cfg;
  uint damage_low;
  uint damage_high;
  byte armor_type;
  
  cur_hp = GameState_GetCurHP();
  if (cur_hp < 1) {
    return;
  }
  armor_type = *(byte *)(payload + 0x17) & 3;
  if (armor_type == 2) {
    health_cfg = RobotCfgTab_GetHealthCalc();
    damage_low = (uint)*(byte *)(health_cfg + 7);
    damage_high = (uint)*(byte *)(health_cfg + 6) << 8;
  }
  else if (armor_type == 3) {
    health_cfg = RobotCfgTab_GetHealthCalc();
    damage_low = (uint)*(byte *)(health_cfg + 9);
    damage_high = (uint)*(byte *)(health_cfg + 8) << 8;
  }
  else {
    damage_low = 0;
    if (armor_type != 1) goto LAB_00421ec8;
    health_cfg = RobotCfgTab_GetHealthCalc();
    damage_low = (uint)*(byte *)(health_cfg + 5);
    damage_high = (uint)*(byte *)(health_cfg + 4) << 8;
  }
  damage_low = damage_low | damage_high;
LAB_00421ec8:
  GameState_SetCurHP(cur_hp - damage_low & (int)~(cur_hp - damage_low) >> 0x1f);
  return;
}


