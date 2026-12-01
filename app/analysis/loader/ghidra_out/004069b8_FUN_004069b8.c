/* 004069b8 FUN_004069b8 */

void FUN_004069b8(undefined1 param_1,undefined1 param_2,byte param_3)

{
  undefined1 uVar1;
  undefined *puVar2;
  byte local_res8 [8];
  
  puVar2 = PTR___bss_start_00406a00;
  uVar1 = *PTR___bss_start_00406a00;
  local_res8[0] = param_3;
  printf(PTR_s____upgrade____d_00406a04,(uint)param_3);
  *puVar2 = 0;
  FUN_00401560(5,7,0x1f,param_1,param_2,0x1502,local_res8,1);
  *puVar2 = uVar1;
  return;
}


