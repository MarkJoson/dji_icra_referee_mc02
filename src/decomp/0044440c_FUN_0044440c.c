/* 0044440c FUN_0044440c (added from Ghidra) */

bool FUN_0044440c(void)

{
  bool is_exact;
  undefined1 fixed_uint;
  int cmp_rc;
  undefined8 as_double;
  
  /* Check that double -> integer -> double round-trips exactly (soft-float helpers). */
  fixed_uint = __fixunsdfsi();
  as_double = __floatsidf(fixed_uint);
  cmp_rc = __eqdf2((int)((ulonglong)as_double >> 0x20),(int)as_double);
  if (cmp_rc == 0) {
    fixed_uint = __fixunsdfsi();
    as_double = __floatsidf(fixed_uint);
    cmp_rc = __eqdf2((int)((ulonglong)as_double >> 0x20),(int)as_double);
    is_exact = cmp_rc == 0;
  }
  else {
    is_exact = false;
  }
  return is_exact;
}


