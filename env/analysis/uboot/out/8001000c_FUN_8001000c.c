/* 8001000c FUN_8001000c */

/* WARNING: This function may have set the stack pointer */

void FUN_8001000c(void)

{
  int *unaff_retaddr;
  
  (**(code **)(*unaff_retaddr + 8))();
  return;
}


