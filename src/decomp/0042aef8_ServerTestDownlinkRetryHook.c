/* 0042aef8 ServerTestDownlinkRetryHook */

void ServerTestDownlinkRetryHook(int hook_arg)

{
  byte robot_id;
  byte robot_type;
  int seq;
  int pkt;
  
  pkt = *(int_u *)(hook_arg + 8);
  seq = ((uint)(*(ushort *)(pkt + 0x1b) >> 8) | (uint)*(ushort *)(pkt + 0x1b) << 8) + 1;
  *(char *)(pkt + 0x1c) = (char)((uint)seq >> 8);
  robot_id = *(byte *)(pkt + 1);
  *(char *)(pkt + 0x1b) = (char)((uint)(seq * 0x100) >> 8);
  robot_type = *(byte *)(pkt + 2);
  append_crc8(pkt,4);
  append_crc16(pkt,((ushort)robot_id | (robot_type & 0xf) << 8) + 0x11);
  return;
}


