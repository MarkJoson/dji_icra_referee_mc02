/* 004312ac update_random_ip_addr */

/* WARNING: Removing unreachable block (ram,0x00431348) */

void update_random_ip_addr(int req_ptr)

{
  uint robot_id;
  int status;
  char ip_last_octet;
  unsigned char __pad16[16]; unsigned char __frame[20];
#define rand_buf (*( byte (*)[12] )( __frame + 0 ))
  robot_id = sysparam_get_robotid();
  if ((robot_id - 1 & 0xff) < 200) {
    if (0xb < robot_id) {
      ip_last_octet = '\0';
      if (robot_id < 0x70) {
        ip_last_octet = ((char)robot_id + -100) * '\x05' + 'F';
      }
      goto LAB_00431318;
    }
    ip_last_octet = (char)(robot_id << 2);
  }
  else {
    robot_id = 1;
    ip_last_octet = '\x04';
  }
  ip_last_octet = (char)robot_id + ip_last_octet + '\x0f';
LAB_00431318:
  status = read_dev_urandom(rand_buf,1);
  if (status != 0) {
    status = rand();
    rand_buf[0] = (byte)status;
  }
  *(byte *)(req_ptr + 3) = ip_last_octet + rand_buf[0] % 5;
  return;
}


