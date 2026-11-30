/* 00439120 atidle */

undefined4 atidle(void)

{
  undefined1 local_18 [8];
  undefined4 local_10;
  
  local_18[0] = 2;
  local_10 = ATSHA_ISendNBytes(local_18,1);
  atca_delay_ms(1);
  return local_10;
}


