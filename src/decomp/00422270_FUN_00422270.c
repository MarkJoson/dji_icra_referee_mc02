/* 00422270 light_manager_forward_cmd_0x1502_cb (was FUN_00422270) */
/* file-local light command constant */
#define k_cmd_light_forward_0x1502 0x1502 /* command id forwarded to the light modules */

void light_manager_forward_cmd_0x1502_cb(undefined4 event_id,int payload) __asm__("FUN_00422270");
void light_manager_forward_cmd_0x1502_cb(undefined4 event_id,int payload)

{
  undefined1 sendcfg_req_buf [24];
  
  g_light_1502_last_byte = *(undefined1 *)(payload + 0xf);
  protocol_sendcfg_receiver(sendcfg_req_buf,5,7,0x1f);
  protocol_sendcfg_attr(sendcfg_req_buf,1,0,0,0);
  protocol_sendcfg_version(sendcfg_req_buf,1);
  protocol_send(sendcfg_req_buf,k_cmd_light_forward_0x1502,&g_light_1502_last_byte,1);
  return;
}


