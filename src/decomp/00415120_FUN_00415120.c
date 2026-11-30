/* 00415120 ui_page_stack_push (was FUN_00415120) */
#define k_ui_page_stack_max_depth 0x30
undefined4 ui_page_stack_push(uint *stack,uint page) __asm__("FUN_00415120");
undefined4 ui_page_stack_push(uint *stack,uint page) /* stack: [0]=depth, [2..]=entries; page: entry to push */

{
  uint depth; /* current stack depth */
  
  if ((stack == (uint *)0x0) || (depth = *stack, k_ui_page_stack_max_depth < depth)) {
    return 0;
  }
  *stack = depth + 1;
  stack[depth + 2] = page;
  return 1;
}


