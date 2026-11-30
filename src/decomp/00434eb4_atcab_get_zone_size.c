/* 00434eb4 atcab_get_zone_size */

undefined4 atcab_get_zone_size(char param_1,undefined4 param_2,undefined4 *param_3)

{
  undefined4 uVar1;
  
  if (param_3 == (undefined4 *)0x0) {
    return 0xe2;
  }
  if (param_1 == '\x01') {
    uVar1 = 0x40;
  }
  else {
    uVar1 = 0x58;
    if (param_1 != '\0') {
      if (param_1 != '\x02') {
        return 0xe2;
      }
      uVar1 = 0x20;
    }
  }
  *param_3 = uVar1;
  return 0;
}


