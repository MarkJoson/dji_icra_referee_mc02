/* 00010148 OLED_WriteByte */

void OLED_WriteByte(char param_1,char param_2)

{
  char cVar1;
  
  cVar1 = '\b';
  gpio_set_value(2,param_2 != '\0');
  do {
    gpio_set_value(1,0);
    cVar1 = cVar1 + -1;
    gpio_set_value(0,param_1 < '\0');
    param_1 = param_1 << 1;
    gpio_set_value(1,1);
  } while (cVar1 != '\0');
  return;
}


