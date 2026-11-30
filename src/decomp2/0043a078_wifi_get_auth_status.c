/* 0043a078 wifi_get_auth_status */

/* WARNING: Removing unreachable block (ram,0x0043a0c8) */

int wifi_get_auth_status(void)

{
  longlong lVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  timeval local_10;
  
  iVar2 = DAT_0048a310;
  if (DAT_0048a310 == 0) {
    gettimeofday(&local_10,(__timezone_ptr_t)0x0);
    lVar1 = (longlong)local_10.tv_sec * 1000 + (longlong)(local_10.tv_usec / 1000);
    uVar4 = (uint)lVar1;
    uVar3 = uVar4 - DAT_00492e8c;
    if (((int)((ulonglong)lVar1 >> 0x20) - DAT_00492e88 != (uint)(uVar4 < uVar3)) ||
       (iVar2 = 0xfe, 10000 < uVar3)) {
      iVar2 = 0;
    }
  }
  return iVar2;
}


