/* 004131a8 server_heartbeat_update_handle (was FUN_004131a8) */
/* event_id: unused; payload: 0xffff heartbeat event data */

void server_heartbeat_update_handle(undefined4 event_id,int payload) __asm__("FUN_004131a8");
void server_heartbeat_update_handle(undefined4 event_id,int payload)

{
  if (*(char *)(payload + 8) == -0x80) {
    g_game_server_heartbeat_time = get_systemtime_ms(1);
  }
  return;
}


