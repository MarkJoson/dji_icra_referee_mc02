/* 0043b808 compare_array */

undefined4 compare_array(int param_1,int param_2,int param_3)

{
  int iVar1;
  
  iVar1 = 0;
  while( true ) {
    if (iVar1 == param_3) {
      return 0x15;
    }
    if (*(char *)(param_1 + iVar1) != *(char *)(param_2 + iVar1)) break;
    iVar1 = iVar1 + 1;
  }
  return 0;
}


