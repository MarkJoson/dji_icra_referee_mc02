/* 00441a80 event_publisher_init */

int event_publisher_init(int_u *param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  unsigned char __pad16[16]; unsigned char __frame[28];
#define local_18 (*( int (*)[2] )( __frame + 0 ))
#define local_10 (*( undefined4 * )( __frame + 8 ))
#define local_c (*( undefined4 * )( __frame + 12 ))

  local_10 = param_2;
  local_c = param_3;
  local_18[0] = FUN_004415d0(param_2);
  if (local_18[0] == 0) {
    iVar1 = FUN_00441608(local_18,local_10,local_c);
    if (iVar1 == 0) {
      *param_1 = local_18[0];
    }
  }
  else {
    *param_1 = local_18[0];
    iVar1 = 0;
  }
  return iVar1;
}


