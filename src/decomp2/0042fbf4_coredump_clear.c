/* 0042fbf4 coredump_clear */

void coredump_clear(void)

{
  fix_system("rm -rf /root/corefile/*");
  return;
}


