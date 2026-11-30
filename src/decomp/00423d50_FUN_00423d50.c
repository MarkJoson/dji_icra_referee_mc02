#define CBK(v) ((uint)(v) - 0x400000u < (uint)&__gold_rodata - 0x400000u)
/* 00423d50 light_manager_thread_main (was FUN_00423d50) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

/* file-local light-manager constants */
#define k_light_mode_entry_stride 0x14 /* bytes per light mode table row */
#define k_light_mode_table_bytes 0x244 /* copied light mode handler table bytes */
#define k_light_mode_handler_count 0x1d /* mode handler entries scanned per row */
#define k_light_fx_state_table_size 0x50 /* g_light_fx_state_table clear size */
#define k_light_thread_period_ms 0x32 /* light-manager thread period (50 ms) */
#define k_stimer_period_infinite 0xffffffff /* stimer "no timeout" period */
#define k_hp_percent_full 100 /* HP is reported as a 0..100 percentage */

void light_manager_thread_main(void) __asm__("FUN_00423d50");
void light_manager_thread_main(void)

{
  int table_offset;
  uint3 active_color_tmp;
  int phase_state;
  undefined **p_mode_tbl_end;
  undefined4 heat_threshold;
  uint effect_mask_acc;
  int table_step;
  undefined4 *p_fx_state;
  uint server_light_bits;
  undefined4 scratch_u32;
  undefined *p_handler_fn;
  undefined *p_handler_arg;
  uint module_work;
  undefined *p_handler_arg_end;
  int call_rv;
  int tbl_byte_offset;
  uint light_bits_work;
  int_u *p_fx_state_entry;
  char *p_pending_flag;
  uint mask_work;
  undefined **p_handler_tbl;
  char offline_count;
  undefined8 vital_mask64;
  unsigned char __pad16[16]; unsigned char __frame[2090];
#define fault_inuse_buf (*( char (*)[16] )( __frame + 0 ))
#define real_offline_lo (*( uint * )( __frame + 24 ))
#define real_offline_hi (*( uint * )( __frame + 28 ))
#define real_offline_buf (*( char (*)[8] )( __frame + 32 ))
#define fault_inuse_lo (*( uint * )( __frame + 40 ))
#define fault_inuse_hi (*( uint * )( __frame + 44 ))
#define module_index (*( uint * )( __frame + 56 ))
#define offline_mask_lo (*( uint * )( __frame + 60 ))
  undefined1 fault_inuse_buf2 [8];

  undefined1 time_base [8];

  g_light_shooter_timer_0 = stimer_creat("shooter_timer[0]",k_stimer_period_infinite,0,0,light_manager_shooter_heat_timer0_cb);
  g_light_shooter_timer_1 = stimer_creat("shooter_timer[1]",k_stimer_period_infinite,0,0,light_manager_shooter_heat_timer1_cb);
  g_light_shooter_timer_2 = stimer_creat("shooter_timer[2]",k_stimer_period_infinite,0,0,light_manager_shooter_heat_timer2_cb);
  event_subscriber_init(&g_light_event_subscriber,0);
  event_subscribe(&g_light_event_subscriber,0x1200,0x26,2,light_manager_shooter_speed_heat_cb);
  event_subscribe(&g_light_event_subscriber,0x1502,0x12,2,light_manager_forward_cmd_0x1502_cb);
  phase_state = 0;
  call_rv = 0;
  do {
    table_step = 0;
    do {
      tbl_byte_offset = table_step * 2;
      table_offset = table_step + phase_state;
      table_step = table_step + 4;
      *(undefined4 *)((int)&g_light_fx_config_table + table_offset) =
           *(undefined4 *)((int)&g_light_mode_handler_args + call_rv + tbl_byte_offset);
    } while (table_step != k_light_mode_entry_stride);
    phase_state = phase_state + k_light_mode_entry_stride;
    call_rv = phase_state * 2;
  } while (phase_state != k_light_mode_table_bytes);
  RobotState_ModuleOnlineDec(0);
  RobotState_ModuleOnlineDec(1);
  RobotState_ModuleOnlineDec(2);
  RobotState_ModuleOnlineDec(3);
  RobotState_ModuleOnlineDec(4);
  RobotState_ModuleOnlineDec(5);
  RobotState_ModuleOnlineDec(6);
  RobotState_ModuleOnlineDec(7);
  RobotState_ModuleOnlineDec(8);
  RobotState_ModuleOnlineDec(9);
  RobotState_ModuleOnlineDec(10);
  RobotState_ModuleOnlineDec(0xb);
  RobotState_ModuleOnlineDec(0xc);
  RobotState_ModuleOnlineDec(0xe);
  memset(&g_light_fx_state_table,0,k_light_fx_state_table_size);
  g_light_event_pending_word0 = 0;
  g_light_event_pending_word2 = 0;
  g_light_event_pending_word4 = 0;
  p_fx_state = &g_light_fx_state_table;
  p_handler_tbl = &p_light_mode_handler_table;
  do {
    p_mode_tbl_end = p_handler_tbl + 2;
    *p_fx_state = *p_handler_tbl;
    p_handler_arg = p_handler_tbl[1];
    p_fx_state[2] = 0;
    p_fx_state[1] = p_handler_arg;
    p_fx_state = p_fx_state + 4;
    p_handler_tbl = p_mode_tbl_end;
  } while (p_mode_tbl_end != &p_light_mode_handler_table_group1);
  phase_state = sysparam_get_robotcolor();
  g_light_robot_color = (undefined1)phase_state;
  if (phase_state == 2) {
    g_light_active_color._2_2_ = CONCAT11(100,(char)g_light_active_color);
    g_light_active_color = (uint)g_light_active_color._2_2_;
    g_light_enemy_color_b = 100;
    g_light_enemy_color = 0;
    g_light_team_color_b0 = 100;
    g_light_team_color_b2 = 0;
  }
  else {
    g_light_active_color._1_3_ = g_light_active_color._1_3_ & 0xffff;
    active_color_tmp = g_light_active_color._1_3_;
    g_light_active_color = CONCAT13(100,g_light_active_color._1_3_);
    g_light_active_color._2_2_ = (ushort)(byte)active_color_tmp;
    g_light_enemy_color_b = 0;
    g_light_enemy_color = g_light_active_color._0_2_;
    g_light_team_color_b0 = 0;
    g_light_team_color_b2 = 100;
  }
  g_light_team_color_b1 = 0;
  phase_state = 2;
  get_systemtime(1,time_base);
  do {
    p_pending_flag = &g_light_event_pending_0;
    light_bits_work = 0;
    event_msg_process(&g_light_event_subscriber);
    do {
      if (*p_pending_flag != '\0') {
        (&g_light_fx_state_param)[light_bits_work * 0x10] = p_pending_flag[1];
        server_light_bits = light_bits_work & 0xff;
        *p_pending_flag = '\0';
        if (server_light_bits == 2) {
          if (g_light_event_pending_word2._1_1_ != '\0') {
            g_light_fx_tick_b = 0;
          }
        }
        else if (server_light_bits < 3) {
          if (server_light_bits == 1) {
            if (g_light_event_pending_3 != '\0') {
              g_light_fx_tick_a = 0;
              light_manager_send_reset_cmd_0x1162(2);
              scratch_u32 = 2;
              goto LAB_004240b4;
            }
          }
          else {
LAB_00424078:
            if (g_light_event_pending_1 != '\0') {
              g_light_fx_tick_main = 0;
              light_manager_send_reset_cmd_0x1162(1);
              scratch_u32 = 1;
LAB_004240b4:
              light_manager_send_solid_cmd_0x1154(scratch_u32,g_light_active_color);
            }
          }
        }
        else if (server_light_bits == 3) {
          if ((char)g_light_event_pending_word2 != '\0') {
            g_light_fx_tick_c = 0;
          }
        }
        else {
          if (server_light_bits != 4) goto LAB_00424078;
          if ((char)g_light_event_pending_word4 != '\0') {
            g_light_fx_tick_d = 0;
          }
        }
      }
      light_bits_work = light_bits_work + 1;
      p_pending_flag = p_pending_flag + 2;
    } while (light_bits_work != 5);
    light_bits_work = GameState_GetLightEffect();
    server_light_bits = GameState_GetServerLightEffect();
    scratch_u32 = GameState_GetShootHeat(0);
    heat_threshold = GameState_GetShootHeatThreshold(0);
    call_rv = __gtsf2(scratch_u32,heat_threshold);
    if (call_rv < 1) {
LAB_00424188:
      g_light_shooter_fx_mask = g_light_shooter_fx_mask & 0xfffe;
    }
    else {
      scratch_u32 = GameState_GetShootHeatThreshold(0);
      call_rv = __gtsf2(scratch_u32,0);
      if (call_rv < 1) goto LAB_00424188;
      g_light_shooter_fx_mask = g_light_shooter_fx_mask | 1;
    }
    scratch_u32 = GameState_GetShootHeat(1);
    heat_threshold = GameState_GetShootHeatThreshold(1);
    call_rv = __gtsf2(scratch_u32,heat_threshold);
    if (call_rv < 1) {
LAB_004241e8:
      g_light_shooter_fx_mask = g_light_shooter_fx_mask & 0xfffb;
    }
    else {
      scratch_u32 = GameState_GetShootHeatThreshold(1);
      call_rv = __gtsf2(scratch_u32,0);
      if (call_rv < 1) goto LAB_004241e8;
      g_light_shooter_fx_mask = g_light_shooter_fx_mask | 4;
    }
    scratch_u32 = GameState_GetShootHeat(2);
    heat_threshold = GameState_GetShootHeatThreshold(2);
    call_rv = __gtsf2(scratch_u32,heat_threshold);
    if (call_rv < 1) {
LAB_00424248:
      g_light_shooter_fx_mask = g_light_shooter_fx_mask & 0xffef;
    }
    else {
      scratch_u32 = GameState_GetShootHeatThreshold(2);
      call_rv = __gtsf2(scratch_u32,0);
      if (call_rv < 1) goto LAB_00424248;
      g_light_shooter_fx_mask = g_light_shooter_fx_mask | 0x10;
    }
    RobotState_ModuleGetRealOffline(real_offline_buf);
    module_state_errno_fault_inuse_get(fault_inuse_buf);
    offline_count = fault_inuse_buf[0];
    module_state_errno_fault_inuse_get(fault_inuse_buf2);
    module_work = 1;
    offline_mask_lo = real_offline_lo;
    mask_work = real_offline_hi;
    if ((real_offline_hi & 0x7fe) != 0) {
      do {
        module_index = module_work;
        module_work = module_state_errno_get(module_work);
        if ((0x52 < module_work) && (call_rv = module_state_errno_get(module_index), call_rv != 0xff)) {
          module_work = ~(1 << (module_index & 0x1f));
          offline_count = offline_count + -1;
          offline_mask_lo = offline_mask_lo & (int)module_work >> 0x1f;
          mask_work = mask_work & module_work;
        }
        module_work = module_index + 1;
      } while (module_work != 0xb);
    }
    offline_mask_lo = fault_inuse_lo | offline_mask_lo;
    mask_work = fault_inuse_hi | mask_work;
    vital_mask64 = RobotCfgTab_GetVitalModuleMask();
    mask_work = mask_work & (uint)vital_mask64;
    offline_mask_lo = offline_mask_lo & (uint)((ulonglong)vital_mask64 >> 0x20);
    call_rv = RobotState_GetWorkMode();
    module_work = offline_mask_lo;
    if (call_rv == 0) {
      effect_mask_acc = g_light_effect_mask | 2;
    }
    else {
      effect_mask_acc = g_light_effect_mask & 0xfffffffd;
    }
    if ((server_light_bits & 8) == 0) {
      effect_mask_acc = effect_mask_acc & 0xfffffffb;
    }
    else {
      effect_mask_acc = effect_mask_acc | 4;
    }
    if ((server_light_bits & 0x400) == 0) {
      effect_mask_acc = effect_mask_acc & 0xfffffff7;
    }
    else {
      effect_mask_acc = effect_mask_acc | 8;
    }
    if ((g_light_shooter_fx_mask & 0x15) == 0) {
      effect_mask_acc = effect_mask_acc & 0xffffffef;
    }
    else {
      effect_mask_acc = effect_mask_acc | 0x10;
    }
    if ((g_light_shooter_fx_mask & 0x2a) == 0) {
      g_light_effect_mask = effect_mask_acc & 0xffffffdf;
    }
    else {
      g_light_effect_mask = effect_mask_acc | 0x20;
    }
    if ((offline_mask_lo == 0 && mask_work == 0) || (call_rv = GameState_GetProgress(), call_rv == 5)) {
      g_light_effect_mask = g_light_effect_mask & 0xffffffbf;
      if ((module_work != 0 || mask_work != 0) ||
         ((offline_count == '\0' && real_offline_buf[0] == '\0' || (call_rv = GameState_GetProgress(), call_rv == 5))
         )) goto LAB_0042446c;
      g_light_effect_mask = g_light_effect_mask | 0x80;
LAB_00424480:
      if ((offline_count == '\0' && real_offline_buf[0] == '\0') || (call_rv = GameState_GetProgress(), call_rv != 5)
         ) goto LAB_004244bc;
      g_light_effect_mask = g_light_effect_mask | 0x100;
LAB_004244f0:
      mask_work = g_light_effect_mask & 0xfffffdff;
    }
    else {
      g_light_effect_mask = g_light_effect_mask | 0x40;
LAB_0042446c:
      g_light_effect_mask = g_light_effect_mask & 0xffffff7f;
      if (module_work == 0 && mask_work == 0) goto LAB_00424480;
LAB_004244bc:
      g_light_effect_mask = g_light_effect_mask & 0xfffffeff;
      if ((module_work == 0 && mask_work == 0) || (call_rv = GameState_GetProgress(), call_rv != 5))
      goto LAB_004244f0;
      mask_work = g_light_effect_mask | 0x200;
    }
    if ((server_light_bits & 6) == 0) {
      mask_work = mask_work & 0xfffffbff;
    }
    else {
      mask_work = mask_work | 0x400;
    }
    if ((server_light_bits & 1) == 0) {
      mask_work = mask_work & 0xfffff7ff;
    }
    else {
      mask_work = mask_work | 0x800;
    }
    if ((server_light_bits & 0x80) == 0) {
      mask_work = mask_work & 0xffffefff;
    }
    else {
      mask_work = mask_work | 0x1000;
    }
    if ((server_light_bits & 3) == 3) {
      g_light_effect_mask = mask_work | 0x2000;
    }
    else {
      g_light_effect_mask = mask_work & 0xffffdfff;
    }
    call_rv = RobotState_GetWorkMode();
    if (call_rv != 0) {
      if ((light_bits_work & 0x200000) == 0) {
        g_light_effect_mask = g_light_effect_mask & 0xffffbfff;
      }
      else {
        g_light_effect_mask = g_light_effect_mask | 0x4000;
        call_rv = GameState_GetCurHP();
        if (0 < call_rv) {
          g_light_white_effect_timer = k_stimer_period_infinite;
        }
      }
      if ((light_bits_work & 0x100000) == 0) {
        g_light_effect_mask = g_light_effect_mask & 0xffff7fff;
      }
      else {
        g_light_effect_mask = g_light_effect_mask | 0x8000;
      }
    }
    if ((server_light_bits & 0x40) != 0) {
      g_light_effect_mask = g_light_effect_mask | 0x10000;
    }
    mask_work = k_hp_percent_full; /* 100% */
    call_rv = GameState_GetMaxHP();
    if (0 < call_rv) {
      call_rv = GameState_GetCurHP();
      table_step = GameState_GetMaxHP();
      if (table_step == 0) {
        trap(0x1c00);
      }
      mask_work = (call_rv * k_hp_percent_full) / table_step & 0xff;
    }
    call_rv = GameState_GetProgress();
    if (((call_rv == 6) || (99 < g_light_revive_progress)) || (0x13 < mask_work)) {
      GameState_ClearLightEffectBits(0x1000000);
    }
    if ((light_bits_work & 0x1000000) == 0) {
      g_light_effect_mask = g_light_effect_mask & 0xfffdffff;
    }
    else {
      g_light_effect_mask = g_light_effect_mask | 0x20000;
    }
    call_rv = GameState_GetCurHP();
    if (call_rv == 0) {
      mask_work = g_light_effect_mask | 0x40000;
    }
    else {
      mask_work = g_light_effect_mask & 0xfffbffff;
    }
    if ((server_light_bits & 0x20) == 0) {
      mask_work = mask_work & 0xfff7ffff;
    }
    else {
      mask_work = mask_work | 0x80000;
    }
    if ((server_light_bits & 0x100) == 0) {
      mask_work = mask_work & 0xffefffff;
    }
    else {
      mask_work = mask_work | 0x100000;
    }
    if ((light_bits_work & 0x400000) == 0) {
      mask_work = mask_work & 0xffbfffff;
    }
    else {
      mask_work = mask_work | 0x400000;
    }
    if ((light_bits_work & 0x2000000) == 0) {
      g_light_effect_mask = mask_work & 0xfbffffff;
    }
    else {
      g_light_effect_mask = mask_work | 0x4000000;
    }
    if (((server_light_bits & 0x800) == 0) ||
       ((call_rv = sysparam_get_robottype(), call_rv != 0x80 &&
        (call_rv = sysparam_get_robottype(), call_rv != 4)))) {
      light_bits_work = g_light_effect_mask & 0xf7ffffff;
    }
    else {
      light_bits_work = g_light_effect_mask | 0x8000000;
    }
    if (lurk_state == '\x01') {
      g_light_effect_mask = light_bits_work | 0x10000000;
    }
    else {
      g_light_effect_mask = light_bits_work & 0xefffffff;
    }
    if (phase_state == 1) {
      p_fx_state_entry = &g_light_fx_state_table;
      p_handler_tbl = &p_light_mode_handler_table;
      do {
        if (*(char *)(p_fx_state_entry + 3) != '\0') {
          p_handler_fn = *p_handler_tbl;
          p_handler_arg = p_handler_tbl[1];
          phase_state = 0;
          light_bits_work = 0;
          do {
            p_handler_arg_end = (undefined *)((int_u *)((int)p_handler_tbl + phase_state))[1];
            if ((p_handler_arg < p_handler_arg_end) && ((1 << (light_bits_work & 0x1f) & g_light_effect_mask) != 0)) {
              p_handler_fn = *(undefined **)((int)p_handler_tbl + phase_state);
              p_handler_arg = p_handler_arg_end;
            }
            light_bits_work = light_bits_work + 1;
            phase_state = phase_state + 0x28;
          } while (light_bits_work != k_light_mode_handler_count);
          if (p_handler_arg != (undefined *)p_fx_state_entry[1]) {
            if ((undefined *)*p_fx_state_entry != p_handler_fn) {
              p_fx_state_entry[2] = 0;
            }
            *p_fx_state_entry = (int)p_handler_fn;
            p_fx_state_entry[1] = (int)p_handler_arg;
          }
          if (CBK(*p_fx_state_entry)) {
            (*(code *)*p_fx_state_entry)();
          }
        }
        p_fx_state_entry = p_fx_state_entry + 4;
        p_handler_tbl = p_handler_tbl + 2;
      } while ((ushort *)p_fx_state_entry != &g_light_shooter_fx_mask);
      phase_state = 2;
    }
    else {
      phase_state = 1;
    }
    sleepms_until(1,time_base,k_light_thread_period_ms);
  } while( true );
}


