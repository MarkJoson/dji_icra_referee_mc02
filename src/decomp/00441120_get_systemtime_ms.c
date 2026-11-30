/* 00441120 get_systemtime_ms */

/* WARNING: Removing unreachable block (ram,0x0044115c) */

int get_systemtime_ms(undefined4 param_1)

{
  unsigned char __pad16[16]; unsigned char __frame[1020];
#define local_10 (*( int_u * )( __frame + 0 ))
#define local_c (*( int_u * )( __frame + 4 ))

  get_systemtime(param_1,&local_10);
  return local_10 * 1000 + local_c / 1000;
}


