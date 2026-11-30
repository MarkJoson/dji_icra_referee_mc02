/* 00421ce8 hp_calc_shooter_hurt_cb (was FUN_00421ce8) */
/* event_id: unused; payload: hurt percent; cur_hp/damage: HP arithmetic */

void hp_calc_shooter_hurt_cb(undefined4 event_id,int payload) __asm__("FUN_00421ce8");
void hp_calc_shooter_hurt_cb(undefined4 event_id,int payload)

{
  int cur_hp;
  undefined4 scaled_damage;
  int damage;
  undefined4 hurt_fraction;
  
  cur_hp = GameState_GetCurHP();
  if (cur_hp < 1) {
    return;
  }
  hurt_fraction = *(undefined4 *)(payload + 4);
  scaled_damage = GameState_GetMaxHP();
  scaled_damage = __floatsisf(scaled_damage);
  scaled_damage = __mulsf3(hurt_fraction,scaled_damage);
  scaled_damage = __divsf3(scaled_damage,k_common_percent_scale_100);
  scaled_damage = __addsf3(scaled_damage,k_common_round_half_f);
  damage = __fixsfsi(scaled_damage);
  GameState_SetCurHP(cur_hp - damage & ~(cur_hp - damage) >> 0x1f);
  return;
}


