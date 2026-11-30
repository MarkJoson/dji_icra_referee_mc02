/* 0042aee0 server_test_signal_exit_cb (was FUN_0042aee0) */
void server_test_signal_exit_cb(void) __asm__("FUN_0042aee0");
void server_test_signal_exit_cb(void)

{
  key_deinit();
                    /* WARNING: Subroutine does not return */
  exit(0);
}


