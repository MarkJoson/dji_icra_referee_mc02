/* 00407930 FUN_00407930 */

undefined4 FUN_00407930(void)

{
  FILE *pFVar1;
  size_t sVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  undefined4 local_4c;
  undefined4 local_48;
  undefined4 local_44;
  undefined4 local_40;
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  size_t local_18;
  
  local_58 = 0;
  local_54 = 0;
  local_50 = 0;
  local_4c = 0;
  local_48 = 0;
  local_44 = 0;
  local_40 = 0;
  local_3c = 0;
  local_38 = 0;
  local_34 = 0;
  local_30 = 0;
  local_2c = 0;
  local_28 = 0;
  local_24 = 0;
  local_20 = 0;
  local_1c = 0;
  pFVar1 = popen(PTR_s_cat__etc_robomaster_config_appmd_004079f8,PTR_s_r_0040973c_0x14_004079fc);
  if (pFVar1 == (FILE *)0x0) {
    puts(PTR_s_popen_ERROR_00407a04);
LAB_004079ce:
    printf(PTR_s_get_appmd5_faield__00407a08);
  }
  else {
    sVar2 = fread(&local_38,1,0x20,pFVar1);
    pclose(pFVar1);
    if ((int)sVar2 < 1) goto LAB_004079ce;
  }
  local_58 = 0;
  local_54 = 0;
  local_50 = 0;
  local_4c = 0;
  local_48 = 0;
  local_44 = 0;
  local_40 = 0;
  local_3c = 0;
  pFVar1 = popen(PTR_s_md5sum__usr_bin_wifiapp__awk___p_00407a00,PTR_s_r_0040973c_0x14_004079fc);
  if (pFVar1 == (FILE *)0x0) {
    puts(PTR_s_popen_ERROR_00407a04);
  }
  else {
    local_18 = fread(&local_58,1,0x20,pFVar1);
    pclose(pFVar1);
    if (0 < (int)local_18) goto LAB_004079b2;
  }
  printf(PTR_s_get_appmd5_faield__00407a08);
LAB_004079b2:
  iVar3 = memcmp(&local_38,&local_58,0x20);
  uVar4 = 0;
  if (iVar3 != 0) {
    puts(PTR_s_md5_check_failed__00407a0c);
    uVar4 = 0xffffffff;
  }
  return uVar4;
}


