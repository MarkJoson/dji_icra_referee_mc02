/* 004068bc FUN_004068bc */

undefined4 FUN_004068bc(int param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = FUN_00407e88();
  if (iVar1 == param_1) {
    iVar1 = FUN_004076cc(PTR_s__etc_robomaster_config_loader_pa_00406930,param_2,param_3,0);
    if (0 < iVar1) {
      uVar2 = FUN_00407e88();
      FUN_00407680(PTR_s__etc_robomaster_config_loader_pa_00406930,uVar2,param_3,0);
      return 0;
    }
    uVar2 = 0xffffffff;
  }
  else {
    if (-1 < param_1) {
      FUN_004076cc(PTR_s__tmp_tmp_bin_0040692c,param_2,param_3,param_1);
      return 0;
    }
    FUN_004076cc(PTR_s__etc_robomaster_config_app_param_00406928,param_2,param_3,
                 param_1 + DAT_00406924);
    uVar2 = 0;
  }
  return uVar2;
}


