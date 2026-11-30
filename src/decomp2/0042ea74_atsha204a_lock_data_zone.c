/* 0042ea74 atsha204a_lock_data_zone */

byte atsha204a_lock_data_zone(void)

{
  int iVar1;
  byte bVar2;
  char local_10;
  char local_f [11];
  
  local_f[0] = '\0';
  local_10 = '\0';
  iVar1 = atcab_is_locked(0,local_f);
  if ((iVar1 == 0) && (iVar1 = atcab_is_locked(1,&local_10), iVar1 == 0)) {
    bVar2 = 1;
    if ((local_f[0] != '\0') && (bVar2 = 2, local_10 == '\0')) {
      iVar1 = atcab_lock_data_zone();
      bVar2 = -(iVar1 != 0) & 3;
    }
  }
  else {
    bVar2 = 3;
  }
  return bVar2;
}


