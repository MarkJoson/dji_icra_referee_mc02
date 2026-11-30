/* 004411c8 get_timediff_us */

int get_timediff_us(undefined4 param_1,int *param_2)

{
  int local_10;
  int local_c;
  
  get_systemtime(param_1,&local_10);
  return (local_10 - *param_2) * 1000000 + (local_c - param_2[1]);
}


