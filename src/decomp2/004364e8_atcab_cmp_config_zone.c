/* 004364e8 atcab_cmp_config_zone */

int atcab_cmp_config_zone(int param_1,undefined1 *param_2)

{
  int iVar1;
  int iVar2;
  undefined1 auStack_90 [16];
  undefined1 auStack_80 [112];
  
  if (param_1 == 0) {
    iVar2 = 0xe2;
  }
  else {
    iVar2 = 0xe2;
    if (param_2 != (undefined1 *)0x0) {
      *param_2 = 0;
      iVar2 = atcab_read_config_zone(auStack_90);
      if ((iVar2 == 0) && (iVar1 = memcmp(auStack_80,(void *)(param_1 + 0x10),0x24), iVar1 == 0)) {
        *param_2 = 1;
      }
    }
  }
  return iVar2;
}


