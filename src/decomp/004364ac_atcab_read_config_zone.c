/* 004364ac atcab_read_config_zone */

undefined4 atcab_read_config_zone(int param_1)

{
  undefined4 uVar1;
  
  uVar1 = 0xe2;
  if (param_1 != 0) {
    uVar1 = atcab_read_bytes_zone(0,0,0,param_1,0x58);
  }
  return uVar1;
}


