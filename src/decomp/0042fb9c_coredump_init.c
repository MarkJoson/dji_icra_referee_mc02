/* 0042fb9c coredump_init */

void coredump_init(void)

{
  undefined4 enable;
  
  enable = sysparam_get_coredump_enable();
  set_coredump_enable(enable,0);
  return;
}


