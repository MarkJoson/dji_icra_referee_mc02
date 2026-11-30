/* 0043b808 compare_array */
/* Renamed: param_1 -> a, param_2 -> b, param_3 -> len, iVar1 -> i */

undefined4 compare_array(int a,int b,int len)

{
  int i;
  
  i = 0;
  while( true ) {
    if (i == len) {
      return 0x15;
    }
    if (*(char *)(a + i) != *(char *)(b + i)) break;
    i = i + 1;
  }
  return 0;
}


