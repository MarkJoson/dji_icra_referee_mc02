/* 0041360c game_state_update_handle (was FUN_0041360c) */
void game_state_update_handle(undefined4 event_id,int payload) __asm__("FUN_0041360c");
void game_state_update_handle(undefined4 event_id,int payload)

{
  ushort speed_limit_raw;
  uint field_word;
  int call_rv;
  undefined4 float_arg;
  undefined4 threshold_f;
  uint scratch_u32;
  char game_progress;
  int heat_entry_offset;
  int heat_index;
  undefined4 *p_heat_last;
  undefined4 *p_heat_threshold_last;
  undefined1 sendcfg_req_buf [24]; /* sendcfg packet scratch */
  unsigned char __pad16[16]; unsigned char __frame[4626];
#define shoot_heat_be (*( undefined4 * )( __frame + 0 ))
#define shoot_threshold_be (*( undefined4 * )( __frame + 4 ))
#define shoot_speed_be (*( undefined4 * )( __frame + 8 ))
#define speed_limits_raw (*( ushort (*)[6] )( __frame + 12 ))

  speed_limits_raw[0] = *(ushort *)(payload + 0x4d) >> 8 | *(ushort *)(payload + 0x4d) << 8;
  speed_limits_raw[1] = *(ushort *)(payload + 0x4f) >> 8 | *(ushort *)(payload + 0x4f) << 8;
  speed_limits_raw[2] = *(ushort *)(payload + 0x51) >> 8 | *(ushort *)(payload + 0x51) << 8;
  scratch_u32 = (uint)(*(ushort *)(payload + 0x4b) >> 8) | (*(ushort *)(payload + 0x4b) & 0xff) << 8;
  field_word = Power_GetThreshold();
  if (field_word != scratch_u32) {
    Power_SetThreshold((int)(short)scratch_u32);
  }
  game_progress = *(char *)(payload + 0xf);
  if (game_progress == '\x05') {
    call_rv = GameState_GetProgress();
    if (call_rv != 5) {
      PowerResetPowerBuffer();
    }
    game_progress = *(char *)(payload + 0xf);
  }
  if ((game_progress == '\x06') && (call_rv = GameState_GetProgress(), call_rv != 6)) {
    protocol_sendcfg_receiver(sendcfg_req_buf,2,7,0x1f);
    protocol_sendcfg_attr(sendcfg_req_buf,2,500,1,0);
    protocol_sendcfg_version(sendcfg_req_buf,1);
    protocol_send(sendcfg_req_buf,0x100a,0,0);
  }
  GameState_SetProgress(*(undefined1 *)(payload + 0xf));
  GameState_SetRemainTime(*(ushort *)(payload + 0x10) >> 8 | *(ushort *)(payload + 0x10) << 8);
  field_word = *(uint *)(payload + 0x12);
  GameState_SetUtcTime
            (field_word << 0x18 | field_word >> 0x18 | (field_word & 0xff0000) >> 8 | (field_word & 0xff00) << 8);
  GameState_SetLevel(*(undefined1 *)(payload + 0x1e));
  field_word = *(uint *)(payload + 0x1a);
  GameState_SetMaxHP(field_word << 0x18 | field_word >> 0x18 | (field_word & 0xff0000) >> 8 | (field_word & 0xff00) << 8
                    );
  field_word = *(uint *)(payload + 0x1f);
  GameState_SetServerLightEffect
            (field_word << 0x18 | field_word >> 0x18 | (field_word & 0xff0000) >> 8 | (field_word & 0xff00) << 8);
  heat_entry_offset = 0;
  call_rv = 0;
  do {
    heat_entry_offset = payload + heat_entry_offset;
    float_arg = HOST_ENDIAN_FLOAT(*(undefined4 *)(heat_entry_offset + 0x23));
    GameState_SetShootHeat(call_rv,float_arg);
    float_arg = HOST_ENDIAN_FLOAT(*(undefined4 *)(heat_entry_offset + 0x2f));
    GameState_SetShootHeatThreshold(call_rv,float_arg);
    float_arg = HOST_ENDIAN_FLOAT(*(undefined4 *)(heat_entry_offset + 0x3b));
    heat_index = call_rv + 1;
    GameState_SetShootHeatCD(call_rv,float_arg);
    heat_entry_offset = heat_index * 4;
    call_rv = heat_index;
  } while (heat_index != 3);
  GameState_SetAliveState(*(ushort *)(payload + 0x47) >> 8 | *(ushort *)(payload + 0x47) << 8);
  p_heat_threshold_last = &g_game_shoot_heat_threshold_last;
  p_heat_last = &g_game_shoot_heat_last;
  field_word = 0;
  GameState_SetBaseInvertedShield
            (*(ushort *)(payload + 0x49) >> 8 | *(ushort *)(payload + 0x49) << 8);
  do {
    float_arg = Shooter_GetSpeedThreshold(field_word);
    speed_limit_raw = speed_limits_raw[field_word];
    threshold_f = __floatsisf(speed_limit_raw);
    call_rv = __nesf2(float_arg,threshold_f);
    if (call_rv != 0) {
      float_arg = __floatunsisf(speed_limit_raw);
      Shooter_SetSpeedThreshold(field_word,float_arg);
    }
    threshold_f = *p_heat_last;
    float_arg = GameState_GetShootHeat(field_word);
    call_rv = __nesf2(threshold_f,float_arg);
    if (call_rv == 0) {
      threshold_f = *p_heat_threshold_last;
      float_arg = GameState_GetShootHeatThreshold(field_word);
      call_rv = __nesf2(threshold_f,float_arg);
      if (call_rv != 0) goto LAB_00413990;
    }
    else {
LAB_00413990:
      float_arg = GameState_GetShootHeat(field_word);
      shoot_heat_be = HOST_ENDIAN_FLOAT(float_arg);
      float_arg = GameState_GetShootHeatThreshold(field_word);
      shoot_threshold_be = HOST_ENDIAN_FLOAT(float_arg);
      float_arg = Shooter_GetSpeedThreshold(field_word);
      shoot_speed_be = HOST_ENDIAN_FLOAT(float_arg);
      if ((field_word & 0xff) == 1) {
        float_arg = 1;
        scratch_u32 = 1;
LAB_00413a28:
        protocol_sendcfg_receiver(sendcfg_req_buf,3,float_arg,scratch_u32);
      }
      else if ((field_word & 0xfd) == 0) {
        float_arg = 0;
        scratch_u32 = field_word;
        goto LAB_00413a28;
      }
      protocol_send_v0(sendcfg_req_buf,0x1202,&shoot_heat_be,0xc);
      float_arg = GameState_GetShootHeat(field_word);
      *p_heat_last = float_arg;
      float_arg = GameState_GetShootHeatThreshold(field_word);
      *p_heat_threshold_last = float_arg;
    }
    field_word = field_word + 1;
    p_heat_threshold_last = p_heat_threshold_last + 1;
    p_heat_last = p_heat_last + 1;
    if (field_word == 3) {
      field_word = *(uint *)(payload + 0x16);
      if ((((field_word & 0xff) == 0 && field_word >> 0x18 == 0) && (field_word >> 8 & 0xff00) == 0) &&
          (field_word & 0xff00) == 0) {
        call_rv = GameState_GetCurHP();
        if (call_rv < 1) {
          return;
        }
        enterDeadState();
        field_word = 0;
      }
      else {
        call_rv = GameState_GetCurHP();
        if (call_rv == 0) {
          enterLiveState();
        }
        field_word = *(uint *)(payload + 0x16);
        field_word = field_word << 0x18 | field_word >> 0x18 | field_word >> 8 & 0xff00 | (field_word & 0xff00) << 8;
      }
      GameState_SetCurHP(field_word);
      return;
    }
  } while( true );
}


