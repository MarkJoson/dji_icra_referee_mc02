/* 00425c1c light_manager_offline */

void light_manager_offline(byte module_type)

{
  /* wave 2: module_type selects which light events are marked pending. */
  if (module_type < 2) {
    g_light_event_pending_1 = 0;
    g_light_event_pending_3 = 0;
    g_light_event_pending_0 = 1;
    g_light_event_pending_2 = 1;
    return;
  }
  if (module_type == 2) {
    g_light_event_pending_word2._1_1_ = 0;
    g_light_event_pending_word2._0_1_ = 1;
    return;
  }
  return;
}


