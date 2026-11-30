/* 0042a704 rm_autotest_set_forword_cb (was FUN_0042a704) */
void rm_autotest_set_forword_cb(undefined4 unused,int pkt) __asm__("FUN_0042a704");
void rm_autotest_set_forword_cb(undefined4 unused,int pkt)

{
  set_forword_mode(*(undefined1 *)(pkt + 0xf));
  return;
}


