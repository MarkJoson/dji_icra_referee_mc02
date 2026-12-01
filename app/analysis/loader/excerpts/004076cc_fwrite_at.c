/* 004076cc FUN_004076cc */

size_t FUN_004076cc(char *param_1,void *param_2,size_t param_3,int param_4)

{
  FILE *__stream;
  size_t sVar1;
  
  __stream = fopen(param_1,PTR_DAT_00407710);
  if (__stream == (FILE *)0x0) {
    printf(PTR_s_fopen__s_Error_00407714,param_1);
    sVar1 = 0xffffffff;
  }
  else {
    fseek(__stream,param_4 << 2,0);
    sVar1 = fwrite(param_2,4,param_3,__stream);
    fclose(__stream);
  }
  return sVar1;
}


