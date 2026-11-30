/* 0043adec protocol_link_test_relase */
/* Renamed: param_1 -> target, ppuVar1 -> node, ppuVar4 -> next_node, puVar2 -> next_link, puVar3 -> prev_link */

void protocol_link_test_relase(undefined **target)

{
  undefined **node;
  undefined4 *next_link;
  undefined *prev_link;
  undefined **next_node;
  
  node = (undefined **)p_protocol_link_test_list;
  next_node = *(undefined ***)p_protocol_link_test_list;
  while (node != &p_protocol_link_test_list) {
    if (node == target) {
      pthread_mutex_lock((pthread_mutex_t *)debug_mutex);
      prev_link = *target;
      next_link = (undefined4 *)target[1];
      *(undefined4 **)(prev_link + 4) = next_link;
      *next_link = prev_link;
      pthread_mutex_unlock((pthread_mutex_t *)debug_mutex);
      protocol_port_free(target);
    }
    node = next_node;
    next_node = (undefined **)*next_node;
  }
  return;
}


