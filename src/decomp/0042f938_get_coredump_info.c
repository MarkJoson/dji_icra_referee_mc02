/* 0042f938 get_coredump_info */

void get_coredump_info(int_u *core_count,undefined4 *core_size_mb)

{
  undefined4 mib_scale_hi;
  undefined4 mib_scale_lo;
  int status;
  DIR *p_core_dir;
  dirent *p_dirent;
  char *p_core_name;
  undefined4 size_mb_f32;
  char *entry_name;
  undefined8 size_total_f64;
  undefined8 file_mib_f64;
  char core_path_buf [512];
  stat file_stat;
  stat dir_stat;
  
  *core_count = 0;
  *core_size_mb = 0;
  status = stat("/root/corefile",&dir_stat);
  if (status == 0) {
    if ((dir_stat.st_nlink & 0xf000) == 0x4000) {
      p_core_dir = opendir("/root/corefile");
      mib_scale_lo = k_coredump_mib_scale_lo;
      mib_scale_hi = k_coredump_mib_scale_hi;
      while( true ) {
        p_dirent = readdir(p_core_dir);
        entry_name = p_dirent->d_name;
        if (p_dirent == (dirent *)0x0) break;
        status = strcmp(entry_name,".");
        if (((status != 0) && (status = strcmp(entry_name,".."), status != 0)) &&
           (p_core_name = strstr(entry_name,"core"), p_core_name != (char *)0x0)) {
          snprintf(core_path_buf,0x200,"/root/corefile/%s",entry_name);
          stat(core_path_buf,&file_stat);
          *core_count = *core_count + 1;
          size_total_f64 = __extendsfdf2(*core_size_mb);
          file_mib_f64 = __floatsidf(file_stat.st_blocks);
          file_mib_f64 = __muldf3((int)((ulonglong)file_mib_f64 >> 0x20),(int)file_mib_f64,mib_scale_hi,mib_scale_lo);
          file_mib_f64 = __muldf3((int)((ulonglong)file_mib_f64 >> 0x20),(int)file_mib_f64,k_coredump_mib_scale_hi,k_coredump_mib_scale_lo);
          size_total_f64 = __adddf3((int)((ulonglong)size_total_f64 >> 0x20),(int)size_total_f64,
                           (int)((ulonglong)file_mib_f64 >> 0x20),(int)file_mib_f64);
          size_mb_f32 = __truncdfsf2((int)((ulonglong)size_total_f64 >> 0x20),(int)size_total_f64);
          *core_size_mb = size_mb_f32;
        }
      }
    }
    else {
      fix_system("rm -rf /root/corefile");
    }
  }
  return;
}


