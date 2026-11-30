/* 004411c8 get_timediff_us */

#define k_usec_per_sec 1000000 /* microseconds per second */

int get_timediff_us(undefined4 clock_id,int_u *start_ts)

{
  unsigned char __pad16[16]; unsigned char __frame[20];
#define sec (*( int_u * )( __frame + 0 ))
#define usec (*( int_u * )( __frame + 4 ))
extern void dbgv(const char*,unsigned);

  unsigned exp_ra; __asm__ volatile("move %0,$31":"=r"(exp_ra));
  /* Elapsed microseconds since start_ts. */
  get_systemtime(clock_id,&sec);
  { unsigned s0; __asm__ volatile("lw %0,76($30)":"=r"(s0)); if(s0!=exp_ra){ dbgv("gtd_chg",s0); dbgv("gtd_exp",exp_ra);} }
  return (sec - *start_ts) * k_usec_per_sec + (usec - start_ts[1]);
}


