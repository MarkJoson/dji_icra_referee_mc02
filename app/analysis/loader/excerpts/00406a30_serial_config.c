/* 00406a30 FUN_00406a30 */

int FUN_00406a30(int param_1,int param_2,int param_3,char param_4,int param_5)

{
  int iVar1;
  int local_d0;
  int local_cc;
  int local_c8;
  int local_c4;
  int local_c0;
  int local_bc;
  int local_b8;
  int local_b4;
  int local_b0;
  int local_ac;
  int local_a8;
  int local_a4;
  int local_a0;
  int local_9c;
  int local_98;
  int local_94;
  speed_t asStack_90 [16];
  termios local_50;
  int local_14;
  
  local_14 = (int)param_4;
  memcpy(asStack_90,PTR_DAT_00406ccc,0x40);
  memcpy(&local_d0,PTR_DAT_00406cd0,0x40);
  iVar1 = tcgetattr(param_1,&local_50);
  if (iVar1 < 0) {
    perror(PTR_s_Unable_to_get_the_attribute_00406ce8);
    return -1;
  }
  local_50.c_cflag = local_50.c_cflag & 0xffffffcf | 0x880;
  if (local_d0 == param_2) {
    iVar1 = 0;
  }
  else if (local_cc == param_2) {
    iVar1 = 1;
  }
  else if (local_c8 == param_2) {
    iVar1 = 2;
  }
  else if (local_c4 == param_2) {
    iVar1 = 3;
  }
  else if (local_c0 == param_2) {
    iVar1 = 4;
  }
  else if (local_bc == param_2) {
    iVar1 = 5;
  }
  else if (local_b8 == param_2) {
    iVar1 = 6;
  }
  else if (local_b4 == param_2) {
    iVar1 = 7;
  }
  else if (local_b0 == param_2) {
    iVar1 = 8;
  }
  else if (local_ac == param_2) {
    iVar1 = 9;
  }
  else if (local_a8 == param_2) {
    iVar1 = 10;
  }
  else if (local_a4 == param_2) {
    iVar1 = 0xb;
  }
  else if (local_a0 == param_2) {
    iVar1 = 0xc;
  }
  else if (local_9c == param_2) {
    iVar1 = 0xd;
  }
  else if (local_98 == param_2) {
    iVar1 = 0xe;
  }
  else {
    iVar1 = 0xf;
    if (param_2 != local_94) {
      puts(PTR_s_Unsupported_baud_rate__00406cd4);
      return -1;
    }
  }
  local_50.c_ospeed = asStack_90[iVar1];
  cfsetispeed(&local_50,local_50.c_ospeed);
  cfsetospeed(&local_50,local_50.c_ospeed);
  if (param_3 == 7) {
    local_50.c_cflag = local_50.c_cflag | 0x20;
  }
  else {
    if (param_3 != 8) {
      puts(PTR_s_Unsupported_data_bits__00406cd8);
      return -1;
    }
    local_50.c_cflag = local_50.c_cflag | 0x30;
  }
  switch(local_14) {
  case 0x45:
  case 0x65:
    local_50.c_cflag = local_50.c_cflag & 0xfffffdff | 0x100;
    break;
  default:
    puts(PTR_s_Unsupported_parity_bits__00406ce0);
    return -1;
  case 0x4e:
  case 0x6e:
    local_50.c_iflag = local_50.c_iflag & 0xffffffef;
    local_50.c_cflag = local_50.c_cflag & 0xfffffeff;
    goto joined_r0x00406c3c;
  case 0x4f:
  case 0x6f:
    local_50.c_cflag = local_50.c_cflag | 0x300;
  }
  local_50.c_iflag = local_50.c_iflag | 0x30;
joined_r0x00406c3c:
  if (param_5 == 1) {
    local_50.c_cflag = local_50.c_cflag & 0xffffffbf;
  }
  else {
    if (param_5 != 2) {
      puts(PTR_s_Unsupported_stop_bits__00406ce4);
      return -1;
    }
    local_50.c_cflag = local_50.c_cflag | 0x40;
  }
  local_50.c_lflag = local_50.c_lflag & 0xffffffe4;
  local_50.c_oflag = local_50.c_oflag & 0xfffffffe;
  local_50.c_cflag = local_50.c_cflag & DAT_00406cdc;
  local_50.c_iflag = local_50.c_iflag & 0xffffe23f;
  tcflush(param_1,0);
  local_50.c_cc[5] = '\x01';
  local_50.c_cc[4] = '\0';
  iVar1 = tcsetattr(param_1,0x540e,&local_50);
  return iVar1 >> 0x1f;
}


