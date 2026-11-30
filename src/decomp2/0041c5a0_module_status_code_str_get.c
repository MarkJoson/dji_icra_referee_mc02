/* 0041c5a0 module_status_code_str_get */

undefined1 * module_status_code_str_get(byte param_1)

{
  if (param_1 == 99) {
    return MODULE_STATUS_CODE_STR_63;
  }
  if (param_1 < 100) {
    if (param_1 == 0x51) {
      return MODULE_STATUS_CODE_STR_51;
    }
    if (param_1 < 0x52) {
      if (param_1 == 2) {
        return MODULE_STATUS_CODE_STR_2;
      }
      if (param_1 < 3) {
        if (param_1 == 0) {
          return MODULE_STATUS_CODE_STR_0;
        }
        if (param_1 == 1) {
          return MODULE_STATUS_CODE_STR_1;
        }
      }
      else {
        if (param_1 == 3) {
          return MODULE_STATUS_CODE_STR_3;
        }
        if (param_1 == 0x50) {
          return MODULE_STATUS_CODE_STR_50;
        }
      }
    }
    else {
      if (param_1 == 0x60) {
        return MODULE_STATUS_CODE_STR_60;
      }
      if (param_1 < 0x61) {
        if (param_1 == 0x52) {
          return MODULE_STATUS_CODE_STR_52;
        }
        if (param_1 == 0x53) {
          return MODULE_STATUS_CODE_STR_53;
        }
      }
      else {
        if (param_1 == 0x61) {
          return MODULE_STATUS_CODE_STR_61;
        }
        if (param_1 == 0x62) {
          return MODULE_STATUS_CODE_STR_62;
        }
      }
    }
  }
  else {
    if (param_1 == 0xa0) {
      return MODULE_STATUS_CODE_STR_A0;
    }
    if (param_1 < 0xa1) {
      if (param_1 == 0x70) {
        return MODULE_STATUS_CODE_STR_70;
      }
      if (param_1 < 0x71) {
        if (param_1 == 100) {
          return MODULE_STATUS_CODE_STR_64;
        }
        if (param_1 == 0x65) {
          return MODULE_STATUS_CODE_STR_65;
        }
      }
      else {
        if (param_1 == 0x71) {
          return MODULE_STATUS_CODE_STR_71;
        }
        if (param_1 == 0x90) {
          return MODULE_STATUS_CODE_STR_90;
        }
      }
    }
    else {
      if (param_1 == 0xa3) {
        return MODULE_STATUS_CODE_STR_A3;
      }
      if (param_1 < 0xa4) {
        if (param_1 == 0xa1) {
          return MODULE_STATUS_CODE_STR_A1;
        }
        if (param_1 == 0xa2) {
          return MODULE_STATUS_CODE_STR_A2;
        }
      }
      else {
        if (param_1 == 0xb0) {
          return MODULE_STATUS_CODE_STR_B0;
        }
        if (param_1 == 0xff) {
          return MODULE_STATUS_CODE_STR_FF;
        }
        if (param_1 == 0xaa) {
          return MODULE_STATUS_CODE_STR_AA;
        }
      }
    }
  }
  return MODULE_STATUS_CODE_STR_RES;
}


