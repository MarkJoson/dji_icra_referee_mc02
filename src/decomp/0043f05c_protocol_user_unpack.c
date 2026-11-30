/* 0043f05c protocol_user_unpack */

undefined4 protocol_user_unpack(int param_1)

{
  extern int rm_quiet; extern void dbgv(const char*,unsigned); static int seen; int dbg_n=0;
  undefined4 *puVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  
  if (param_1 == 0) {
    puVar2 = &DAT_01893578;
    do {
      puVar1 = (undefined4 *)*puVar2;
      puVar3 = *(undefined4 **)*puVar2;
      if(!rm_quiet && !seen){ dbgv("upk_head",(unsigned)(uintptr_t)puVar2); dbgv("upk_h0",(unsigned)(uintptr_t)*puVar2); dbgv("upk_h1",(unsigned)(uintptr_t)puVar2[1]); }
      if(!rm_quiet && !seen && puVar1 != puVar2 && ++dbg_n<20) dbgv("upk_n",(unsigned)(uintptr_t)puVar1);
      while (puVar1 != puVar2) {
        protocol_extract();
        puVar1 = puVar3;
        puVar3 = (undefined4 *)*puVar3;
      }
      puVar2 = puVar2 + 2;
    } while (puVar2 != (undefined4 *)((unsigned char *)&DAT_01893578 + 0x40));
  }
  else {
    protocol_extract();
  }
  return 0;
}


