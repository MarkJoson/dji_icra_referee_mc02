/* 0043a770 get_crc8 */
/* Renamed: param_1 -> data, param_2 -> len, bVar1 -> more */

void get_crc8(int data,int len)

{
  bool more;
  
  len = data + len;
  do {
    more = data != len;
    data = data + 1;
  } while (more);
  return;
}


