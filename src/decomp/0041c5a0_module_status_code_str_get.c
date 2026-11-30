/* 0041c5a0 module_status_code_str_get */

undefined1 * module_status_code_str_get(byte status_code) /* status_code: module status code to describe */

{
  if (status_code == 99) {
    return MODULE_STATUS_CODE_STR_63;
  }
  if (status_code < 100) {
    if (status_code == 0x51) {
      return MODULE_STATUS_CODE_STR_51;
    }
    if (status_code < 0x52) {
      if (status_code == 2) {
        return MODULE_STATUS_CODE_STR_2;
      }
      if (status_code < 3) {
        if (status_code == 0) {
          return MODULE_STATUS_CODE_STR_0;
        }
        if (status_code == 1) {
          return MODULE_STATUS_CODE_STR_1;
        }
      }
      else {
        if (status_code == 3) {
          return MODULE_STATUS_CODE_STR_3;
        }
        if (status_code == 0x50) {
          return MODULE_STATUS_CODE_STR_50;
        }
      }
    }
    else {
      if (status_code == 0x60) {
        return MODULE_STATUS_CODE_STR_60;
      }
      if (status_code < 0x61) {
        if (status_code == 0x52) {
          return MODULE_STATUS_CODE_STR_52;
        }
        if (status_code == 0x53) {
          return MODULE_STATUS_CODE_STR_53;
        }
      }
      else {
        if (status_code == 0x61) {
          return MODULE_STATUS_CODE_STR_61;
        }
        if (status_code == 0x62) {
          return MODULE_STATUS_CODE_STR_62;
        }
      }
    }
  }
  else {
    if (status_code == 0xa0) {
      return MODULE_STATUS_CODE_STR_A0;
    }
    if (status_code < 0xa1) {
      if (status_code == 0x70) {
        return MODULE_STATUS_CODE_STR_70;
      }
      if (status_code < 0x71) {
        if (status_code == 100) {
          return MODULE_STATUS_CODE_STR_64;
        }
        if (status_code == 0x65) {
          return MODULE_STATUS_CODE_STR_65;
        }
      }
      else {
        if (status_code == 0x71) {
          return MODULE_STATUS_CODE_STR_71;
        }
        if (status_code == 0x90) {
          return MODULE_STATUS_CODE_STR_90;
        }
      }
    }
    else {
      if (status_code == 0xa3) {
        return MODULE_STATUS_CODE_STR_A3;
      }
      if (status_code < 0xa4) {
        if (status_code == 0xa1) {
          return MODULE_STATUS_CODE_STR_A1;
        }
        if (status_code == 0xa2) {
          return MODULE_STATUS_CODE_STR_A2;
        }
      }
      else {
        if (status_code == 0xb0) {
          return MODULE_STATUS_CODE_STR_B0;
        }
        if (status_code == 0xff) {
          return MODULE_STATUS_CODE_STR_FF;
        }
        if (status_code == 0xaa) {
          return MODULE_STATUS_CODE_STR_AA;
        }
      }
    }
  }
  return MODULE_STATUS_CODE_STR_RES;
}


