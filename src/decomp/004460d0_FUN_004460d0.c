/* 004460d0 __do_global_ctors_aux (was FUN_004460d0) */

#define k_ctor_terminator 0xffffffff /* -1 terminates the .ctors list */
void __do_global_ctors_aux(void) __asm__("FUN_004460d0");
void __do_global_ctors_aux(void)

{
  undefined4 *p_ctor;
  code *ctor;
  
  /* Run constructors backwards through the .ctors terminator. */
  p_ctor = &g_runtime_ctors_terminator;
  ctor = g_runtime_ctors_terminator;
  while (ctor != (code *)k_ctor_terminator) {
    p_ctor = p_ctor + -1;
    (*ctor)();
    ctor = (code *)*p_ctor;
  }
  return;
}


