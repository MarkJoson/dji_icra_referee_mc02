/* 0042ea24 atsha204a_lock_config_zone */

int atsha204a_lock_config_zone(void)

{
  int iVar1;
  int iVar2;
  char local_10 [12];
  
  local_10[0] = '\0';
  iVar1 = atcab_is_locked(0,local_10);
  iVar2 = 2;
  if ((iVar1 == 0) && (iVar2 = 1, local_10[0] == '\0')) {
    iVar1 = atcab_lock_config_zone();
    iVar2 = (uint)(iVar1 != 0) << 1;
  }
  return iVar2;
}


