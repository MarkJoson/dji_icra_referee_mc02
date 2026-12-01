/* 00407aa0 FUN_00407aa0 */

undefined4 FUN_00407aa0(char *param_1)

{
  FILE *__stream;
  size_t sVar1;
  size_t sVar2;
  int iVar3;
  undefined1 auStack_480 [1024];
  char acStack_80 [64];
  size_t local_40 [5];
  uint local_2c;
  uint local_28;
  int local_24;
  FILE *local_20;
  int local_1c;
  size_t *local_18;
  
  local_2c = 0;
  local_28 = 0;
  local_24 = 0;
  local_40[0] = 0;
  local_40[1] = 0;
  local_40[2] = 0;
  local_40[3] = 0;
  local_40[4] = 0;
  __stream = fopen(param_1,PTR_DAT_00407c44);
  if (__stream == (FILE *)0x0) {
    perror(PTR_s_open_src_bin_file_faild_00407c78);
    return 0xffffffff;
  }
  sVar1 = fread(&local_2c,1,0xc,__stream);
  if (0 < (int)sVar1) {
    if (local_2c == DAT_00407c48) {
      printf(PTR_s_version__x_00407c4c,local_28);
      printf(PTR_s_file_len__d_byte_00407c50,local_24);
      sVar1 = fread(local_40,1,0x14,__stream);
      if (sVar1 == 0) {
        puts(PTR_s_filehead_error_00407c74);
      }
      else {
        local_18 = local_40;
        local_1c = 1;
        while (sVar1 = *local_18, sVar1 == 0) {
LAB_00407b34:
          local_18 = local_18 + 1;
          local_1c = local_1c + 1;
          if (local_1c == 6) {
            fclose(__stream);
            puts(PTR_s_filediv_sucess_00407c54);
            return 0;
          }
        }
        memset(acStack_80,0,0x40);
        sprintf(acStack_80,PTR_s__tmp_file_d_bin_00407c58,local_1c);
        printf(PTR_s_Creat_file__s_len__d_00407c5c,acStack_80,sVar1);
        local_20 = fopen(acStack_80,PTR_DAT_00407c60);
        if (local_20 == (FILE *)0x0) {
          perror(PTR_s_Creat_file_faild_00407c70);
        }
        else {
          do {
            while (0x3ff < (int)sVar1) {
              sVar2 = fread(auStack_480,1,0x400,__stream);
              sVar1 = sVar1 - 0x400;
              fwrite(auStack_480,1,sVar2,local_20);
              if (sVar1 == 0) goto LAB_00407be0;
            }
            sVar2 = fread(auStack_480,1,sVar1,__stream);
            sVar1 = sVar1 - sVar2;
            fwrite(auStack_480,1,sVar2,local_20);
          } while (sVar1 != 0);
LAB_00407be0:
          iVar3 = fclose(local_20);
          if (iVar3 == 0) goto LAB_00407b34;
          printf(PTR_s_cloes_file_fail_00407c64);
        }
        fclose(local_20);
      }
    }
    else {
      printf(PTR_s_magic_error___x_00407c6c,local_2c);
    }
  }
  fclose(__stream);
  puts(PTR_s_filediv_fail_00407c68);
  return 0xffffffff;
}


