/* 00441a80 event_publisher_init */

int event_publisher_init(int *param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  int local_18 [2];
  undefined4 local_10;
  undefined4 local_c;
  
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


