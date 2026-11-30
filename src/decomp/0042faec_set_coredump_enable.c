/* 0042faec set_coredump_enable */

void set_coredump_enable(char enable,char persist)

{
  char *sysctl_cmd;
  char cmd_buf [256];
  undefined1 size_mb_buf [4];
  unsigned char __pad16[16]; unsigned char __frame[16];
#define core_count (*( uint * )( __frame + 0 ))
  if (persist != '\0') {
    sysparam_set_coredump_enable(enable != '\0');
  }
  if (enable != '\0') {
    fix_system("mkdir /root/corefile");
    get_coredump_info(&core_count,size_mb_buf);
    if (core_count < 10) {
      fix_system("echo \"#!/bin/sh\" > /tmp/core_gz.sh");
      snprintf(cmd_buf,0x100,
               "echo \"exec /bin/gzip -f - >\\\"/root/corefile/core%d-\\$1-\\$2.gz\\\"\" >> /tmp/core_gz.sh"
               ,core_count);
      fix_system(cmd_buf);
      fix_system("chmod 755 /tmp/core_gz.sh");
      sysctl_cmd = "sysctl -w kernel.core_pattern=\"|/tmp/core_gz.sh %e %s\"";
      goto LAB_0042fb84;
    }
  }
  sysctl_cmd = "sysctl -w kernel.core_pattern=\" \"";
LAB_0042fb84:
  fix_system(sysctl_cmd);
  return;
}


