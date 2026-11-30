/* 004120e4 crt_run_global_dtors (was FUN_004120e4) */
/* WARNING: Removing unreachable block (ram,0x00412140) */

void crt_run_global_dtors(void) __asm__("FUN_004120e4");
void crt_run_global_dtors(void)

{
  if (g_app_fini_done == '\0') {
    crt_deregister_tm_clones();
    g_app_fini_done = '\x01';
  }
  return;
}


