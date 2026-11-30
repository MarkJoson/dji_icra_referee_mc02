/* 0042faec set_coredump_enable */

void set_coredump_enable(char param_1,char param_2)

{
  char *pcVar1;
  char acStack_110 [256];
  undefined1 auStack_10 [4];
  unsigned char __pad16[16]; unsigned char __frame[16];
#define local_c (*( uint * )( __frame + 0 ))
  if (param_2 != '\0') {
    sysparam_set_coredump_enable(param_1 != '\0');
  }
  if (param_1 != '\0') {
    fix_system("mkdir /root/corefile");
    get_coredump_info(&local_c,auStack_10);
    if (local_c < 10) {
      fix_system("echo \"#!/bin/sh\" > /tmp/core_gz.sh");
      snprintf(acStack_110,0x100,
               "echo \"exec /bin/gzip -f - >\\\"/root/corefile/core%d-\\$1-\\$2.gz\\\"\" >> /tmp/core_gz.sh"
               ,local_c);
      fix_system(acStack_110);
      fix_system("chmod 755 /tmp/core_gz.sh");
      pcVar1 = "sysctl -w kernel.core_pattern=\"|/tmp/core_gz.sh %e %s\"";
      goto LAB_0042fb84;
    }
  }
  pcVar1 = "sysctl -w kernel.core_pattern=\" \"";
LAB_0042fb84:
  fix_system(pcVar1);
  return;
}


