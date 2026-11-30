/* 00431e80 key_read */

undefined4 key_read(void)

{ extern void dbgv(const char*,unsigned); unsigned exp_ra;
  undefined1 key0_event;
  undefined1 key1_event;
  undefined1 key2_event;
  undefined1 key3_event;
  unsigned char __pad16[16]; unsigned char __frame[16];
#define key_result (*( undefined4 * )( __frame + 0 ))
#define key_result (*( ret_t * )( __frame + 0 ))
  { __asm__ volatile("move %0,$31":"=r"(exp_ra)); }
  key0_event = key_scan(0,0xb); { unsigned r; __asm__ volatile("lw %0,100($30)":"=r"(r)); if(r!=exp_ra) dbgv("kr_chg",r); }
  key1_event = key_scan(1,0xc); { unsigned r; __asm__ volatile("lw %0,100($30)":"=r"(r)); if(r!=exp_ra) dbgv("kr_chg",r); }
  key2_event = key_scan(2,0xe); { unsigned r; __asm__ volatile("lw %0,100($30)":"=r"(r)); if(r!=exp_ra) dbgv("kr_chg",r); }
  key3_event = key_scan(3,0x10); { unsigned r; __asm__ volatile("lw %0,100($30)":"=r"(r)); if(r!=exp_ra) dbgv("kr_chg",r); }
  key_result = CONCAT13(key3_event,CONCAT12(key2_event,CONCAT11(key1_event,key0_event)));
  { unsigned r; __asm__ volatile("lw %0,100($30)":"=r"(r)); if(r!=exp_ra) dbgv("kr_ret",r); }

}


