/* 00443fb0 debug_log_binary */

#define k_debug_bin_err 0xffffffff /* -1: null argument */
#define k_proto_cmd_log_bin_cfg 0x83 /* protocol cmd: binary log config */
#define k_proto_cmd_log_bin 0x2d /* protocol cmd: binary log body */

undefined4 debug_log_binary(int data,int len)

{
  undefined4 rc;
  undefined1 tx_buf [28];
  
  /* Send a raw binary log blob over the config/log protocol pair. */
  if ((data == 0) || (len == 0)) {
    rc = k_debug_bin_err;
  }
  else {
    protocol_sendcfg_receiver(tx_buf,k_proto_cmd_log_bin_cfg,0,0);
    protocol_send_v0(tx_buf,k_proto_cmd_log_bin,data,len);
    rc = 0;
  }
  return rc;
}


