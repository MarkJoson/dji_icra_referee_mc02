/* 00431ed8 key_read_raw */

undefined1 key_read_raw(undefined2 gpio_pin)

{
  undefined1 pin_level;
  
  pin_level = gpio_read(gpio_pin);
  return pin_level;
}


