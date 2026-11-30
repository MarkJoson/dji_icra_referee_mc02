/* 00421d90 hp_calc_power_hurt_cb (was FUN_00421d90) */
/* event_id: unused; payload: hurt percent; cur_hp/damage: HP arithmetic */

void hp_calc_power_hurt_cb(undefined4 event_id,undefined4 *payload) __asm__("FUN_00421d90");
void hp_calc_power_hurt_cb(undefined4 event_id,undefined4 *payload)

{
  int cur_hp;
  undefined4 scaled_damage;
  int damage;
  undefined4 hurt_fraction;
  
  cur_hp = GameState_GetCurHP();
  hurt_fraction = *payload;
  if (cur_hp < 1) {
    return;
  }
  scaled_damage = GameState_GetMaxHP();
  scaled_damage = __floatsisf(scaled_damage);
  hurt_fraction = __mulsf3(hurt_fraction,scaled_damage);
  hurt_fraction = __divsf3(hurt_fraction,k_common_percent_scale_100);
  hurt_fraction = __addsf3(hurt_fraction,k_common_round_half_f);
  damage = __fixsfsi(hurt_fraction);
  GameState_SetCurHP(cur_hp - damage & ~(cur_hp - damage) >> 0x1f);
  return;
}


