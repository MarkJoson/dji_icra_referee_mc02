/* 00415164 ui_page_stack_pop (was FUN_00415164) */
int ui_page_stack_pop(int_u *stack) __asm__("FUN_00415164");
int ui_page_stack_pop(int_u *stack) /* stack: [0]=depth, [2..]=entries */

{
  int depth; /* current stack depth (0 = empty) */
  
  if (stack == (int_u *)0x0) {
    return 0;
  }
  depth = *stack;
  if (depth == 0) {
    return 0;
  }
  *stack = depth + -1;
  return stack[depth + 1];
}


