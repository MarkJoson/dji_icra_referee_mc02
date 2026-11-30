/* 0043966c lib_ir_read */

ssize_t lib_ir_read(void *param_1)

{
  ssize_t sVar1;
  
  if (param_1 == (void *)0x0) {
    puts("pointer is null");
    return -1;
  }
  sVar1 = read(DAT_00492d70,param_1,8);
  return sVar1;
}


