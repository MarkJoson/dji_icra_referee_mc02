/* 00412920 sysparam_set_fun_mask */

/* fun_mask: complete function mask word stored in sysparam */

void sysparam_set_fun_mask(undefined4 fun_mask)

{
  g_sysparam_fun_mask = fun_mask;
  g_sysparam_dirty = 1;
  return;
}


