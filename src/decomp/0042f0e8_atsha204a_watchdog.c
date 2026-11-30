/* 0042f0e8 atsha204a_watchdog */

int atsha204a_watchdog(void)

{
  char cVar1;
  int iVar2;
  char *pcVar3;
  int iVar4;
  unsigned char __pad16[16]; unsigned char __frame[384];
#define local_f8 (*( undefined1 (*)[2] )( __frame + 0 ))
#define local_f6 (*( undefined2 * )( __frame + 2 ))
#define local_f0 (*( undefined4 * )( __frame + 8 ))
#define local_e4 (*( undefined4 * )( __frame + 20 ))
#define local_dc (*( undefined4 * )( __frame + 28 ))
#define local_50 (*( undefined4 * )( __frame + 168 ))
#define local_4c (*( undefined4 * )( __frame + 172 ))
#define local_48 (*( undefined4 * )( __frame + 176 ))
#define local_44 (*( undefined4 * )( __frame + 180 ))
#define local_40 (*( undefined4 * )( __frame + 184 ))
#define local_3c (*( undefined1 (*)[4] )( __frame + 188 ))
#define local_2c (*( char (*)[16] )( __frame + 204 ))

  undefined1 *local_f4;

  undefined1 *local_ec;
  char *local_e8;

  undefined *local_e0;

  undefined1 *local_d8;
  undefined1 auStack_d4 [36];
  undefined1 auStack_b0 [32];
  undefined1 auStack_90 [32];
  undefined1 auStack_70 [32];

  undefined4 *local_38;
  undefined1 *local_34;
  undefined1 *local_30;

  undefined1 auStack_1c [12];
  
  oled_disable();
  iVar4 = 0xf8;
  iVar2 = FUN_0042e990();
  if (iVar2 != 0) {
    memset(auStack_70,0x55,0x20);
    iVar4 = atcab_mac(0,0,auStack_70,auStack_90);
    if (iVar4 == 0) {
      local_2c[0] = '\b';
      local_2c[1] = '\0';
      local_2c[2] = '\0';
      local_2c[3] = '\0';
      local_2c[4] = '\0';
      local_2c[5] = '\0';
      local_2c[6] = '\0';
      local_2c[7] = '\0';
      local_2c[8] = '\0';
      local_2c[9] = '\0';
      local_2c[10] = '\0';
      local_2c[0xb] = '\0';
      local_2c[0xc] = 0;
      iVar4 = atcab_checkmac(0,0,auStack_70,auStack_90,local_2c);
      if (iVar4 == 0) {
        iVar4 = atcab_read_serial_number(auStack_1c);
        if (iVar4 == 0) {
          memset(auStack_d4,0,0x24);
          local_38 = &local_50;
          local_50 = 0;
          local_34 = auStack_b0;
          local_30 = auStack_d4;
          local_4c = 0;
          local_48 = 0;
          local_44 = 0;
          local_40 = 0;
          local_3c[0] = 0;
          iVar4 = atcab_nonce_rand();
          if ((iVar4 == 0) && (iVar4 = atcah_nonce(local_3c), iVar4 == 0)) {
            iVar2 = 0;
            do {
              pcVar3 = local_2c + iVar2;
              cVar1 = (char)iVar2;
              iVar2 = iVar2 + 1;
              *pcVar3 = cVar1 + -0x10;
            } while (iVar2 != 0xd);
            local_f8[0] = 1;
            local_e8 = local_2c;
            local_d8 = auStack_d4;
            local_f6 = 0;
            local_f0 = 0;
            local_e4 = 0;
            local_e0 = &DAT_00489db0;
            local_dc = 0;
            local_f4 = auStack_1c;
            local_ec = auStack_90;
            iVar4 = atcah_check_mac(local_f8);
            if ((iVar4 == 0) &&
               (iVar4 = atcab_checkmac(local_f8[0],local_f6,local_f0,local_ec,local_e8), iVar4 == 0)
               ) {
              iVar4 = atcab_release();
            }
          }
        }
      }
    }
  }
  oled_enable();
  return -(uint)(iVar4 != 0);
}


