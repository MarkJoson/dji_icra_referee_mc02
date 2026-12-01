/* 8001407c FUN_8001407c */

void FUN_8001407c(char *param_1)

{
  char cVar1;
  
  FUN_80013fc0();
  while( true ) {
    cVar1 = *param_1;
    param_1 = param_1 + 1;
    if (cVar1 == '\0') break;
    FUN_80017204();
  }
  return;
}


