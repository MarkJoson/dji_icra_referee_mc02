/* 004155f0 UiListAllPage */

void UiListAllPage(void) /* dumps all registered pages and their children */

{
  undefined4 *param2;
  int child_idx; /* child index walker */
  unsigned char __pad16[16]; unsigned char __frame[220];
#define page_stack (*( undefined4 (*)[53] )( __frame + 0 )) /* depth+entries page stack buffer */
  page_stack[0] = 0;
  param2 = p_ui_page_root;
  while (param2 != (undefined4 *)0x0) {
    printf("NAME:%s ADDR:%x\r\n",(char *)*param2,(uint)param2);
    for (child_idx = 0; child_idx <= (int)(uint)*(byte *)((int)param2 + 5);
        child_idx = (child_idx + 1) * 0x1000000 >> 0x18) {
      if (param2[child_idx + 0x25] != 0) {
        ui_page_stack_push(page_stack);
      }
      if (param2[child_idx + 0x45] != 0) {
        ui_page_stack_push(page_stack);
      }
    }
    param2 = (undefined4 *)ui_page_stack_pop(page_stack);
  }
  return;
}


