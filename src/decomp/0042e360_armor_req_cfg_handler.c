/* 0042e360 armor_req_cfg_handler */

void armor_req_cfg_handler(undefined4 unused,int pkt)

{
  armor_send_cfg((uint)*(ushort *)(pkt + 8) << 0x10);
  return;
}


