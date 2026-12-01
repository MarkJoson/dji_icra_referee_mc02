/* 00407828 FUN_00407828 */

int FUN_00407828(char *param_1)

{
  FILE *__stream;
  size_t sVar1;
  char acStack_f8 [128];
  undefined1 auStack_78 [108];
  
  memset(acStack_f8,0,0x80);
  sprintf(acStack_f8,PTR_s_ps___grep___s____grep__v__grep__00407880,param_1);
  __stream = popen(acStack_f8,PTR_s_r_0040973c_0x14_00407884);
  if (__stream == (FILE *)0x0) {
    puts(PTR_s_popen_ERROR_00407888);
    return -1;
  }
  sVar1 = fread(auStack_78,1,100,__stream);
  pclose(__stream);
  return -(uint)((int)sVar1 < 1);
}


