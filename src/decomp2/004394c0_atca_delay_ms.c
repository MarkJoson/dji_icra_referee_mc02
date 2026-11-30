/* 004394c0 atca_delay_ms */

void atca_delay_ms(uint param_1)

{
  usleep((param_1 & 0xffff) * 1000);
  return;
}


