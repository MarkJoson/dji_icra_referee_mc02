/* 0042ea24 atsha204a_lock_config_zone */

int atsha204a_lock_config_zone(void)

{
  int iVar1;
  int iVar2;
  unsigned char __pad16[16]; unsigned char __frame[20];
#define local_10 (*( char (*)[12] )( __frame + 0 ))
  local_10[0] = '\0';
  iVar1 = atcab_is_locked(0,local_10);
  iVar2 = 2;
  if ((iVar1 == 0) && (iVar2 = 1, local_10[0] == '\0')) {
    iVar1 = atcab_lock_config_zone();
    iVar2 = (uint)(iVar1 != 0) << 1;
  }
  return iVar2;
}


