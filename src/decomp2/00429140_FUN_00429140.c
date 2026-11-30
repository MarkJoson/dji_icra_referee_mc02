/* 00429140 FUN_00429140 */

int FUN_00429140(int param_1)

{
  int iVar1;
  undefined4 local_18;
  undefined4 local_14;
  
  local_14 = 0x100000;
  local_18 = 1;
  fix_system("echo 3407872 > /proc/sys/net/core/rmem_default");
  fix_system("echo 3407872 > /proc/sys/net/core/wmem_default");
  fix_system("echo 3407872 > /proc/sys/net/core/rmem_max");
  fix_system("echo 3407872 > /proc/sys/net/core/wmem_max");
  fix_system("echo \"178926 238571 4194304\" > /proc/sys/net/ipv4/udp_mem");
  iVar1 = setsockopt(param_1,0xffff,0x1001,&local_14,4);
  if (((iVar1 == -1) || (iVar1 = setsockopt(param_1,0xffff,0x1002,&local_14,4), iVar1 == -1)) ||
     (iVar1 = setsockopt(param_1,0xffff,4,&local_18,4), iVar1 == -1)) {
    return -1;
  }
  iVar1 = setsockopt(param_1,0xffff,0x20,&local_18,4);
  return iVar1;
}


