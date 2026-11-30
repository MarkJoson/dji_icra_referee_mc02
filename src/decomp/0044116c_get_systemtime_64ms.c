/* 0044116c get_systemtime_64ms */

/* WARNING: Removing unreachable block (ram,0x0044118c) */

undefined4 get_systemtime_64ms(undefined4 param_1)

{
  unsigned char __pad16[16]; unsigned char __frame[1020];
#define local_10 (*( int_u * )( __frame + 0 ))
#define local_c (*( int_u * )( __frame + 4 ))

  get_systemtime(param_1,&local_10);
  return (int)((ulonglong)((longlong)local_10 * 1000 + (longlong)(local_c / 1000)) >> 0x20);
}


