/* 8032ce64 FUN_8032ce64 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_8032ce64(int param_1,int param_2)

{
  char *pcVar1;
  
  if (_DAT_80382250 - 7U < 2) {
    FUN_800be534();
    DAT_80316ab0 = 0x180c0000;
    DAT_80316ab4 = 0x180effff;
    DAT_80316acc = 2;
    DAT_80316ad0 = 2;
    DAT_803169c8 = FUN_800be534;
  }
  else if (_DAT_80382250 - 9U < 2) {
    FUN_800bf244();
    PTR_s_ath9k_803169d8 = s_ar933x_wmac_802d1038;
    DAT_80316ab0 = 0x18100000;
    DAT_80316ab4 = 0x1811ffff;
    DAT_80316acc = 2;
    DAT_80316ad0 = 2;
    DAT_803169bd = (*(uint *)(_DAT_8038224c + 0xac) & 1) == 0;
    if (_DAT_80382254 == 1) {
      DAT_803169c4 = &LAB_800bfecc;
    }
    DAT_803169c8 = FUN_800bf244;
  }
  else {
    if (_DAT_80382250 - 0xbU < 3) {
      pcVar1 = s_ar934x_wmac_802d1054;
    }
    else {
      if (_DAT_80382250 == 0xe) {
        PTR_s_ath9k_803169d8 = s_qca953x_wmac_802d1044;
        DAT_80316ab0 = 0x18100000;
        DAT_80316ab4 = 0x1811ffff;
        DAT_80316acc = 2;
        DAT_80316ad0 = 2;
        DAT_803169bd = (*(uint *)(_DAT_8038224c + 0xb0) & 0x10) == 0;
        DAT_803169c4 = &LAB_800bfecc;
        goto LAB_8032d000;
      }
      if (1 < _DAT_80382250 - 0xfU) {
        trap(0x3000);
        FUN_8032ce64(0,0);
        DAT_803159a8 = s_soc_wmac_eeprom_802d1070;
        return;
      }
      pcVar1 = s_qca955x_wmac_802d1060;
    }
    DAT_80316ab0 = 0x18100000;
    DAT_80316ab4 = 0x1811ffff;
    DAT_80316acc = 0x2f;
    DAT_80316ad0 = 0x2f;
    PTR_s_ath9k_803169d8 = pcVar1;
    if ((*(uint *)(_DAT_8038224c + 0xb0) & 0x10) == 0) {
      DAT_803169bd = 1;
    }
    else {
      DAT_803169bd = 0;
    }
  }
LAB_8032d000:
  if (param_1 != 0) {
    FUN_800644c0(&DAT_803159ac,param_1,0x1000);
  }
  if (param_2 != 0) {
    FUN_800644c0(0x803822b8,param_2,6);
    DAT_803169ac = 0x803822b8;
  }
  FUN_801ddfbc(&PTR_s_ath9k_803169d8);
  return;
}


