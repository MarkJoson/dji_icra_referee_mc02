/* 0042fbc0 get_coredump_free_space */

int get_coredump_free_space(void)

{
  statfs sStack_50;
  
  statfs("/root",&sStack_50);
  return sStack_50.f_bsize * sStack_50.f_bavail;
}


