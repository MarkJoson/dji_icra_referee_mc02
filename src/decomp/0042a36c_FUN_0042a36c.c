/* 0042a36c case_autotest_copy_payload (was FUN_0042a36c) */
void case_autotest_copy_payload(byte *payload,undefined1 *status_out,undefined2 *reply_len) __asm__("FUN_0042a36c");
void case_autotest_copy_payload(byte *payload,undefined1 *status_out,undefined2 *reply_len)

{
  undefined1 scratch [132];
  
  memcpy(scratch,payload + 1,(uint)*payload);
  *reply_len = 1;
  *status_out = 0;
  return;
}


