/* 00407718 FUN_00407718 */

undefined4 FUN_00407718(int param_1,int param_2)

{
  uint uVar1;
  undefined *param4;
  FILE *__stream;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  byte local_1a8 [200];
  char acStack_e0 [200];
  size_t local_18;
  
  param4 = PTR_s__tmp_md5_bin_0040780c;
  memset(local_1a8,0,200);
  memset(acStack_e0,0,200);
  sprintf(acStack_e0,PTR_s_dd_if__s_bs_1_count__d_of__s_00407810,PTR_s__tmp_tmp_bin_00407814,param_2
          ,param4);
  system(acStack_e0);
  memset(acStack_e0,0,200);
  memset(local_1a8,0,200);
  sprintf(acStack_e0,PTR_s_md5sum__s__awk___print__1___00407818,param4);
  __stream = popen(acStack_e0,PTR_s_r_0040973c_0x14_0040781c);
  if (__stream == (FILE *)0x0) {
    puts(PTR_s_popen_ERROR_00407820);
  }
  else {
    local_18 = fread(local_1a8,1,0x40,__stream);
    pclose(__stream);
    if (0 < (int)local_18) {
      uVar1 = -(int)local_1a8;
      uVar6 = 0;
      uVar3 = 0;
      uVar5 = 0;
      if (uVar1 != 0) {
        do {
          uVar4 = (uint)local_1a8[uVar3];
          uVar2 = uVar4 - 0x30 & 0xff;
          if (9 < uVar2) {
            uVar2 = uVar5;
          }
          if (uVar4 - 0x61 < 6) {
            uVar2 = uVar4 - 0x37 & 0xff;
          }
          uVar4 = uVar3 + 1;
          if ((uVar4 & 1) == 0) {
            *(byte *)(param_1 + (int)(uVar3 - 1) / 2) = (byte)uVar2 & 0xf | (byte)(uVar6 << 4);
          }
          else {
            *(byte *)(param_1 + ((int)uVar3 >> 1)) = (byte)uVar2;
            uVar6 = uVar2;
          }
        } while ((uVar4 != 0x20) && (uVar3 = uVar4, uVar5 = uVar2, uVar4 != uVar1));
      }
      return 0;
    }
  }
  puts(PTR_s_md5_operation_faield__00407824);
  return 0xffffffff;
}


