/* 00434f84 atcab_is_locked */

int atcab_is_locked(char param_1,int param_2)

{
  int iVar1;
  undefined1 auStack_18 [2];
  unsigned char __pad16[16]; unsigned char __frame[17];
#define local_16 (*( char * )( __frame + 0 ))
#define local_15 (*( char * )( __frame + 1 ))

  iVar1 = 0xe2;
  if ((param_2 != 0) && (iVar1 = FUN_00434d24(0,0,2,5,auStack_18,4), iVar1 == 0)) {
    if (param_1 == '\0') {
      local_16 = local_15;
    }
    else if (param_1 != '\x01') {
      return 0xe2;
    }
    *(bool *)param_2 = local_16 != 'U';
  }
  return iVar1;
}


