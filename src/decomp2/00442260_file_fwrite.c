/* 00442260 file_fwrite */

size_t file_fwrite(char *param_1,void *param_2,size_t param_3,int param_4)

{
  FILE *__stream;
  size_t sVar1;
  int iVar2;
  
  __stream = fopen(param_1,"a+");
  if (__stream == (FILE *)0x0) {
    printf("fopen %s Error\n",param_1);
    sVar1 = 0xffffffff;
  }
  else {
    iVar2 = fseek(__stream,param_4 << 2,0);
    if (iVar2 < 0) {
      fclose(__stream);
      sVar1 = 0xffffffff;
    }
    else {
      sVar1 = fwrite(param_2,4,param_3,__stream);
      fclose(__stream);
    }
  }
  return sVar1;
}


