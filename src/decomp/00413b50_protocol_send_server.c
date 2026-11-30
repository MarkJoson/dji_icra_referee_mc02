/* 00413b50 protocol_send_server */

/* file-local module constant */
#define k_module_server_id 0x20 /* module-online bit for the server link */

void protocol_send_server
               (undefined1 attr0,undefined2 attr1,undefined1 attr2,undefined1 attr3,
               undefined2 cmd_id,undefined4 packet_data,undefined4 packet_len)

{
  int call_rv;
  undefined1 sendcfg_req_buf [24];
  
  call_rv = RobotState_ModuleIsOnLine(k_module_server_id);
  if (call_rv != 0) {
    call_rv = RobotCfgTab_GetValid();
    if (call_rv != 0) {
      protocol_sendcfg_receiver(sendcfg_req_buf,0x80,0,0);
      protocol_sendcfg_attr(sendcfg_req_buf,attr0,attr1,attr2,attr3);
      protocol_sendcfg_version(sendcfg_req_buf,1);
      protocol_send(sendcfg_req_buf,cmd_id,packet_data,packet_len);
    }
  }
  return;
}


