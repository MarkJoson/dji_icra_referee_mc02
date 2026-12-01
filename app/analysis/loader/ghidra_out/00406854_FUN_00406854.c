/* 00406854 FUN_00406854 */

undefined4 FUN_00406854(int param_1)

{
  int iVar1;
  
  iVar1 = FUN_00407e88();
  if (iVar1 == param_1) {
    FUN_00407628(PTR_s__etc_robomaster_config_loader_pa_004068b4);
    puts(PTR_s_file_del_LOADER_PARAM_PATH_004068b8);
  }
  else {
    if (-1 < param_1) {
      FUN_00407628(PTR_s__tmp_tmp_bin_004068ac);
      puts(PTR_s_file_del_TMP_BIN_PATH_004068b0);
      return 0;
    }
    FUN_00407628(PTR_s__etc_robomaster_config_app_param_004068a4);
    puts(PTR_s_file_del_APP_PARAM_PATH_004068a8);
  }
  return 0;
}


