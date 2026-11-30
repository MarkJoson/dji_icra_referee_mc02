/* 0043b144 protocol_link_test_resend_flush_hook */
/* Renamed: param_1 -> pack, iVar1 -> inner_pack, ppuVar2 -> node, ppuVar3 -> next_node */

void protocol_link_test_resend_flush_hook(int pack)

{
  int inner_pack;
  undefined **node;
  undefined **next_node;
  
  inner_pack = *(int_u *)(pack + 8);
  if (*(short_u *)(inner_pack + 0xd) == 0x104) {
    *(undefined1 *)(inner_pack + 0xf) = *(undefined1 *)(pack + 0x11);
    return;
  }
  if (*(short_u *)(inner_pack + 0xd) == 0x103) {
    node = (undefined **)p_protocol_link_test_list;
    next_node = *(undefined ***)p_protocol_link_test_list;
    while (node != &p_protocol_link_test_list) {
      if (node[2] == *(undefined **)(inner_pack + 0x18)) {
        node[10] = node[10] + 1;
      }
      node = next_node;
      next_node = (undefined **)*next_node;
    }
  }
  return;
}


