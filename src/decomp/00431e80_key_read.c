/* 00431e80 key_read */

undefined4 key_read(void)

{ extern void dbgv(const char*,unsigned); unsigned exp_ra;
  undefined1 uVar1;
  undefined1 uVar2;
  undefined1 uVar3;
  undefined1 uVar4;
  unsigned char __pad16[16]; unsigned char __frame[16];
#define local_10 (*( undefined4 * )( __frame + 0 ))
#define local_10 (*( ret_t * )( __frame + 0 ))
  { __asm__ volatile("move %0,$31":"=r"(exp_ra)); }
  uVar1 = FUN_00431c40(0,0xb); { unsigned r; __asm__ volatile("lw %0,100($30)":"=r"(r)); if(r!=exp_ra) dbgv("kr_chg",r); }
  uVar2 = FUN_00431c40(1,0xc); { unsigned r; __asm__ volatile("lw %0,100($30)":"=r"(r)); if(r!=exp_ra) dbgv("kr_chg",r); }
  uVar3 = FUN_00431c40(2,0xe); { unsigned r; __asm__ volatile("lw %0,100($30)":"=r"(r)); if(r!=exp_ra) dbgv("kr_chg",r); }
  uVar4 = FUN_00431c40(3,0x10); { unsigned r; __asm__ volatile("lw %0,100($30)":"=r"(r)); if(r!=exp_ra) dbgv("kr_chg",r); }
  local_10 = CONCAT13(uVar4,CONCAT12(uVar3,CONCAT11(uVar2,uVar1)));
  { unsigned r; __asm__ volatile("lw %0,100($30)":"=r"(r)); if(r!=exp_ra) dbgv("kr_ret",r); }

}


