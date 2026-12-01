===== 0x407828 FUN_00407828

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


===== 0x407a38 FUN_00407a38

void FUN_00407a38(void)

{
  FUN_00401858(0x8f,PTR_FUN_00407a10_1_00407a48);
  return;
}


===== 0x4085c0 FUN_004085c0

void FUN_004085c0(undefined4 param_1)

{
  *(undefined4 *)PTR_DAT_004085c8 = param_1;
  return;
}


===== 0x4085d8 FUN_004085d8

void FUN_004085d8(undefined4 param_1)

{
  *(undefined4 *)PTR_DAT_004085e0 = param_1;
  return;
}


===== 0x4085e4 FUN_004085e4

undefined4 FUN_004085e4(void)

{
  return *(undefined4 *)PTR_DAT_004085ec;
}


=== 0x4068b0 : no function
INFO  REPORT: Save succeeded for processed file: /rm_deamon (HeadlessAnalyzer)  
