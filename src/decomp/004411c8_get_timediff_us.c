/* 004411c8 get_timediff_us */

int get_timediff_us(undefined4 param_1,int_u *param_2)

{
  unsigned char __pad16[16]; unsigned char __frame[20];
#define local_10 (*( int_u * )( __frame + 0 ))
#define local_c (*( int_u * )( __frame + 4 ))
extern void dbgv(const char*,unsigned);

  unsigned exp_ra; __asm__ volatile("move %0,$31":"=r"(exp_ra));
  get_systemtime(param_1,&local_10);
  { unsigned s0; __asm__ volatile("lw %0,76($30)":"=r"(s0)); if(s0!=exp_ra){ dbgv("gtd_chg",s0); dbgv("gtd_exp",exp_ra);} }
  return (local_10 - *param_2) * 1000000 + (local_c - param_2[1]);
}


