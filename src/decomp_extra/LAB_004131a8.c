/* LAB_004131a8 */

void server_heartbeat_update_handle(undefined4 param_1,int param_2)

{
  if (*(char *)(param_2 + 8) == -0x80) {
    g_game_server_heartbeat_time = get_systemtime_ms(1);
  }
  return;
}


