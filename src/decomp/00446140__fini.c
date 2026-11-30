/* 00446140 _fini */

void _fini(void)

{
  crt_run_global_dtors();
  return;
}


