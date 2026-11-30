/* 00421f00 hp_calc_thread_main (was FUN_00421f00) */
/* file-local HP-thread constants */
#define k_hp_dead_grace_ms 2000 /* delay before a mode-3 robot is forced dead */
#define k_hp_thread_sleep_ms 0x14 /* HP thread loop period (20 ms) */

void hp_calc_thread_main(void) __asm__("FUN_00421f00");
void hp_calc_thread_main(void)

{
  int tmp_int;
  int last_work_mode;
  int last_hp;
  int dead_enter_ms;
  
  event_subscriber_init(&g_hp_calc_event_subscriber,0);
  event_subscribe(&g_hp_calc_event_subscriber,0x1600,0x19,1,0);
  event_subscribe(&g_hp_calc_event_subscriber,0x1000,0x1a,6,0);
  event_subscribe(&g_hp_calc_event_subscriber,0x20000001,4,2,0);
  event_subscribe(&g_hp_calc_event_subscriber,0x20000002,8,2,0);
  event_unsubscribe(&g_hp_calc_event_subscriber,0x1600);
  event_unsubscribe(&g_hp_calc_event_subscriber,0x1000);
  last_hp = 0;
  event_unsubscribe(&g_hp_calc_event_subscriber,0x20000001);
  dead_enter_ms = 0;
  last_work_mode = 0;
  event_unsubscribe(&g_hp_calc_event_subscriber,0x20000002);
  do {
    tmp_int = RobotState_GetWorkMode();
    if (last_work_mode == tmp_int) {
      if (last_work_mode == 3) {
LAB_004220ec:
        tmp_int = get_systemtime_ms(1);
        if (k_hp_dead_grace_ms < (uint)(tmp_int - dead_enter_ms)) {
          tmp_int = GameState_GetCurHP();
          if (0 < tmp_int) {
            enterDeadState();
            GameState_SetCurHP(0);
            power_mgr_config(0,1);
            power_mgr_config(1,1);
            power_mgr_config(2,1);
          }
        }
      }
    }
    else {
      last_work_mode = tmp_int;
      if (tmp_int == 1) {
        event_subscriber_init(&g_hp_calc_event_subscriber,0);
        event_subscribe(&g_hp_calc_event_subscriber,0x1600,0x19,0,hp_calc_ignore_rfid_cb);
        event_subscribe(&g_hp_calc_event_subscriber,0x1000,0x1a,0,hp_calc_apply_damage_cb);
        event_subscribe(&g_hp_calc_event_subscriber,0x20000001,4,0,hp_calc_power_hurt_cb);
        event_subscribe(&g_hp_calc_event_subscriber,0x20000002,8,0,hp_calc_shooter_hurt_cb);
        enterLiveState();
      }
      else {
        event_unsubscribe(&g_hp_calc_event_subscriber,0x1600);
        event_unsubscribe(&g_hp_calc_event_subscriber,0x1000);
        event_unsubscribe(&g_hp_calc_event_subscriber,0x20000001);
        event_unsubscribe(&g_hp_calc_event_subscriber,0x20000002);
        if (tmp_int == 3) {
          dead_enter_ms = get_systemtime_ms(1);
          last_work_mode = 3;
          goto LAB_004220ec;
        }
      }
    }
    event_msg_process(&g_hp_calc_event_subscriber);
    tmp_int = GameState_GetCurHP();
    if (tmp_int == 0) {
      if (((last_hp != 0) && (last_hp = RobotState_GetWorkMode(), last_hp != 0)) &&
         (last_hp = RobotCfgTab_GetValid(), last_hp == 0)) {
        enterDeadState();
      }
    }
    else if (((last_hp == 0) && (last_hp = RobotState_GetWorkMode(), last_hp != 0)) &&
            (last_hp = RobotCfgTab_GetValid(), last_hp == 0)) {
      enterLiveState();
    }
    last_hp = GameState_GetCurHP();
    sleepms(k_hp_thread_sleep_ms);
  } while( true );
}


