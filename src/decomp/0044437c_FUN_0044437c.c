/* 0044437c FUN_0044437c (added from Ghidra) */

bool FUN_0044437c(void)

{
  bool is_exact;
  undefined4 fixed_int;
  int cmp_rc;
  undefined8 as_double;
  
  /* Check that double -> integer -> double round-trips exactly (soft-float helpers). */
  fixed_int = __fixdfsi();
  as_double = __floatsidf(fixed_int);
  cmp_rc = __eqdf2((int)((ulonglong)as_double >> 0x20),(int)as_double);
  if (cmp_rc == 0) {
    fixed_int = __fixdfsi();
    as_double = __floatsidf(fixed_int);
    cmp_rc = __eqdf2((int)((ulonglong)as_double >> 0x20),(int)as_double);
    is_exact = cmp_rc == 0;
  }
  else {
    is_exact = false;
  }
  return is_exact;
}


