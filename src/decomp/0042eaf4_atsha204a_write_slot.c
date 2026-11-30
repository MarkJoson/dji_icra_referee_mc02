/* 0042eaf4 atsha204a_write_slot */

byte atsha204a_write_slot(undefined2 param_1,undefined4 param_2)

{
  int iVar1;
  byte bVar2;
  unsigned char __pad16[16]; unsigned char __frame[20];
#define local_18 (*( char * )( __frame + 0 ))
#define local_17 (*( char (*)[11] )( __frame + 1 ))

  local_17[0] = '\0';
  local_18 = '\0';
  iVar1 = atcab_is_locked(0,local_17);
  if ((iVar1 == 0) && (iVar1 = atcab_is_locked(1,&local_18), iVar1 == 0)) {
    bVar2 = 1;
    if ((local_17[0] != '\0') && (bVar2 = 2, local_18 == '\0')) {
      iVar1 = atcab_write_zone(2,param_1,0,0,param_2,0x20);
      bVar2 = -(iVar1 != 0) & 3;
    }
  }
  else {
    bVar2 = 3;
  }
  return bVar2;
}


