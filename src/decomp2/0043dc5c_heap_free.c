/* 0043dc5c heap_free */

void heap_free(int param_1)

{
  if (param_1 != 0) {
    if (((DAT_00492eb0 & *(uint *)(param_1 + -4)) != 0) && (*(int *)(param_1 + -8) == 0)) {
      *(uint *)(param_1 + -4) = ~DAT_00492eb0 & *(uint *)(param_1 + -4);
      pthread_mutex_lock((pthread_mutex_t *)mem_mutex);
      DAT_00492eb8 = *(int *)(param_1 + -4) + DAT_00492eb8;
      FUN_0043d9a0(param_1 + -8);
      pthread_mutex_unlock((pthread_mutex_t *)mem_mutex);
      return;
    }
  }
  return;
}


