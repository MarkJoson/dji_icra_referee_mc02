/* 0042fbc0 get_coredump_free_space */

int get_coredump_free_space(void)

{
  statfs fs_stat;
  
  statfs("/root",&fs_stat);
  return fs_stat.f_bsize * fs_stat.f_bavail;
}


