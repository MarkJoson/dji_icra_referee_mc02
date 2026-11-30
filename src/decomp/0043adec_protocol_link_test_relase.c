/* 0043adec protocol_link_test_relase */

void protocol_link_test_relase(undefined **param_1)

{
  undefined **ppuVar1;
  undefined4 *puVar2;
  undefined *puVar3;
  undefined **ppuVar4;
  
  ppuVar1 = (undefined **)PTR_LOOP_0048a320;
  ppuVar4 = *(undefined ***)PTR_LOOP_0048a320;
  while (ppuVar1 != &PTR_LOOP_0048a320) {
    if (ppuVar1 == param_1) {
      pthread_mutex_lock((pthread_mutex_t *)debug_mutex);
      puVar3 = *param_1;
      puVar2 = (undefined4 *)param_1[1];
      *(undefined4 **)(puVar3 + 4) = puVar2;
      *puVar2 = puVar3;
      pthread_mutex_unlock((pthread_mutex_t *)debug_mutex);
      protocol_port_free(param_1);
    }
    ppuVar1 = ppuVar4;
    ppuVar4 = (undefined **)*ppuVar4;
  }
  return;
}


