/* 00412da8 ntp_server_set_handle (was FUN_00412da8) */
/* event_id: unused; payload: 0x37 NTP server address */

void ntp_server_set_handle(undefined4 event_id,int payload) __asm__("FUN_00412da8");
void ntp_server_set_handle(undefined4 event_id,int payload)

{
  ntp_set_server_main(*(undefined4 *)(payload + 0xf));
  sysparam_set_ntp_ip(*(undefined4 *)(payload + 0xf));
  g_game_ntp_configured = 1;
  return;
}


