/* 00425ba4 light_manager_online */

void light_manager_online(undefined1 module_type)

{
  /* wave 2: module_type selects which light events are marked pending. */
  switch(module_type) {
  case 0:
  case 1:
    g_light_event_pending_1 = 1;
    g_light_event_pending_3 = 1;
    g_light_event_pending_0 = 1;
    g_light_event_pending_2 = 1;
    return;
  case 2:
    g_light_event_pending_word2._1_1_ = 1;
    g_light_event_pending_word2._0_1_ = 1;
    return;
  case 3:
    g_light_event_pending_word2._3_1_ = 1;
    g_light_event_pending_word2._2_1_ = 1;
    return;
  case 4:
    g_light_event_pending_word4._1_1_ = 1;
    g_light_event_pending_word4._0_1_ = 1;
  }
  return;
}


