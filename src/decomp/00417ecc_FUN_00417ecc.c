/* 00417ecc FUN_00417ecc (added from Ghidra) */

void FUN_00417ecc(void)

{
  if ((g_sysparam_factory_pending == '\x01') && (beginning_flag != '\0')) {
    beginning_flag = '\0';
  }
  return;
}


