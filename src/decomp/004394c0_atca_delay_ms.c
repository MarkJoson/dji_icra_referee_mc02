/* 004394c0 atca_delay_ms */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

void atca_delay_ms(uint delay_ms)

{
  usleep((delay_ms & 0xffff) * 1000);
  return;
}


