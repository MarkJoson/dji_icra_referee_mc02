/* 00436d74 atcab_write_config_zone */

int atcab_write_config_zone(int param_1)

{
  int iVar1;
  
  if (param_1 == 0) {
    iVar1 = 0xe2;
  }
  else {
    iVar1 = atcab_write_bytes_zone(0,0,0x10,param_1 + 0x10,0x48);
    if ((iVar1 == 0) && (iVar1 = atcab_updateextra(0,*(undefined1 *)(param_1 + 0x54)), iVar1 == 0))
    {
      iVar1 = atcab_updateextra(1,*(undefined1 *)(param_1 + 0x55));
      return iVar1;
    }
  }
  return iVar1;
}


