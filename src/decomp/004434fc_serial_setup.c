/* 004434fc serial_setup */

int serial_setup(int param_1,int param_2,int param_3,char param_4,int param_5)

{
  int iVar1;
  int iVar2;
  speed_t __speed;
  unsigned char __pad16[16]; unsigned char __frame[21662];
#define local_d0 (*( int (*)[16] )( __frame + 0 ))
#define local_90 (*( speed_t (*)[16] )( __frame + 64 ))
#define local_50 (*( uint * )( __frame + 128 ))
#define local_4c (*( uint * )( __frame + 132 ))
#define local_48 (*( uint * )( __frame + 136 ))
#define local_44 (*( uint * )( __frame + 140 ))
#define local_3b (*( cc_t * )( __frame + 149 ))
#define local_3a (*( cc_t * )( __frame + 150 ))

  memcpy(local_90,&DAT_00474800,0x40);
  memcpy(local_d0,&DAT_00474840,0x40);
  iVar1 = tcgetattr(param_1,(termios *)&local_50);
  if (iVar1 < 0) {
    perror("Unable to get the attribute");
  }
  else {
    local_48 = local_48 & 0xffffffcf | 0x880;
    iVar1 = 0;
    do {
      iVar2 = iVar1 + 1;
      if (param_2 == local_d0[iVar1]) {
        __speed = local_90[iVar1];
        cfsetispeed((termios *)&local_50,__speed);
        cfsetospeed((termios *)&local_50,__speed);
        if (param_3 == 7) {
          local_48 = local_48 | 0x20;
        }
        else {
          if (param_3 != 8) {
            return -1;
          }
          local_48 = local_48 | 0x30;
        }
        if (param_4 == 'O') {
LAB_0044368c:
          local_50 = local_50 | 0x30;
          local_48 = local_48 | 0x300;
          goto LAB_004436c8;
        }
        if (param_4 < 'P') {
          if (param_4 == 'E') {
LAB_004436a8:
            local_50 = local_50 | 0x30;
            local_48 = local_48 & 0xfffffdff | 0x100;
            goto LAB_004436c8;
          }
          if (param_4 != 'N') {
            return -1;
          }
        }
        else if (param_4 != 'n') {
          if (param_4 == 'o') goto LAB_0044368c;
          if (param_4 != 'e') {
            return -1;
          }
          goto LAB_004436a8;
        }
        local_50 = local_50 & 0xffffffef;
        local_48 = local_48 & 0xfffffeff;
LAB_004436c8:
        if (param_5 == 1) {
          local_48 = local_48 & 0xffffffbf;
        }
        else {
          if (param_5 != 2) {
            return -1;
          }
          local_48 = local_48 | 0x40;
        }
        local_44 = local_44 & 0xffffffe4;
        local_4c = local_4c & 0xfffffffe;
        local_48 = local_48 & 0x7fffffff;
        local_50 = local_50 & 0xffffe23f;
        tcflush(param_1,0);
        local_3a = '\x01';
        local_3b = '\0';
        iVar1 = tcsetattr(param_1,0x540e,(termios *)&local_50);
        return iVar1 >> 0x1f;
      }
      iVar1 = iVar2;
    } while (iVar2 != 0x10);
  }
  return -1;
}


