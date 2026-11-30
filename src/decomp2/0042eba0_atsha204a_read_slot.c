/* 0042eba0 atsha204a_read_slot */

void atsha204a_read_slot(undefined2 param_1,undefined4 param_2)

{
  int iVar1;
  char local_18 [12];
  
  local_18[0] = '\0';
  iVar1 = atcab_is_locked(1,local_18);
  if ((iVar1 == 0) && (local_18[0] != '\0')) {
    atcab_read_bytes_zone(2,param_1,0,param_2,0x20);
  }
  return;
}


