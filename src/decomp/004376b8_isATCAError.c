/* 004376b8 isATCAError */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

undefined4 isATCAError(char *rsp_packet)

{
  byte device_status;
  int cmp_result;
  undefined4 atca_status;
  byte expected_status;
  undefined1 ok_header [8];
  
  memcpy(ok_header,&k_atca_ok_resp_header,4);
  cmp_result = memcmp(rsp_packet,ok_header,4);
  atca_status = 0;
  if ((cmp_result != 0) && (*rsp_packet == '\x04')) {
    device_status = rsp_packet[1];
    if (device_status == 0xf) {
      atca_status = 0xf4;
    }
    else {
      if (device_status < 0x10) {
        if (device_status == 1) {
          return 0xd1;
        }
        atca_status = 0xd2;
        expected_status = 3;
      }
      else {
        if (device_status == 0x11) {
          return 0xf3;
        }
        atca_status = 0xd4;
        expected_status = 0xff;
      }
      if (device_status != expected_status) {
        atca_status = 0xe1;
      }
    }
  }
  return atca_status;
}


