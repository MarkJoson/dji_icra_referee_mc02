/* 00407680 FUN_00407680 */

size_t FUN_00407680(char *param_1,void *param_2,size_t param_3,int param_4)

{
  FILE *__stream;
  size_t sVar1;
  
  __stream = fopen(param_1,PTR_s_r_0040973c_0x14_004076c4);
  if (__stream == (FILE *)0x0) {
    printf(PTR_s_fopen__s_Error_004076c8,param_1);
    sVar1 = 0xffffffff;
  }
  else {
    fseek(__stream,param_4 << 2,0);
    sVar1 = fread(param_2,4,param_3,__stream);
    fclose(__stream);
  }
  return sVar1;
}


