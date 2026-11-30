/* 0042fb9c coredump_init */

void coredump_init(void)

{
  undefined4 uVar1;
  
  uVar1 = sysparam_get_coredump_enable();
  set_coredump_enable(uVar1,0);
  return;
}


