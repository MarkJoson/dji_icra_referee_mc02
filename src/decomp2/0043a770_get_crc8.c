/* 0043a770 get_crc8 */

void get_crc8(int param_1,int param_2)

{
  bool bVar1;
  
  param_2 = param_1 + param_2;
  do {
    bVar1 = param_1 != param_2;
    param_1 = param_1 + 1;
  } while (bVar1);
  return;
}


