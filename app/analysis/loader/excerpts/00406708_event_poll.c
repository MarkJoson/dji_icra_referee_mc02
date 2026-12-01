/* 00406708 FUN_00406708 */

char FUN_00406708(uint param_1)

{
  int iVar1;
  
  pthread_mutex_lock((pthread_mutex_t *)PTR_DAT_00406744);
  if ((param_1 & 0xffff) == (uint)*(ushort *)(PTR_DAT_00406748 + (param_1 & 0xffff) * 8)) {
    iVar1 = *(int *)((int)(PTR_DAT_00406748 + (param_1 & 0xffff) * 8) + 4);
    pthread_mutex_unlock((pthread_mutex_t *)PTR_DAT_00406744);
    return (iVar1 == 0) + '\x01';
  }
  pthread_mutex_unlock((pthread_mutex_t *)PTR_DAT_00406744);
  return '\x03';
}


