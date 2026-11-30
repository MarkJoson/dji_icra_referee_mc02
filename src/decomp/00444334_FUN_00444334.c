/* 00444334 FUN_00444334 (added from Ghidra) */

bool FUN_00444334(void)

{
  bool is_exact;
  short fixed_int;
  int cmp_rc;
  undefined8 as_double;
  
  /* Check that double -> integer -> double round-trips exactly (soft-float helpers). */
  fixed_int = __fixdfsi();
  as_double = __floatsidf((int)fixed_int);
  cmp_rc = __eqdf2((int)((ulonglong)as_double >> 0x20),(int)as_double);
  if (cmp_rc == 0) {
    fixed_int = __fixdfsi();
    as_double = __floatsidf((int)fixed_int);
    cmp_rc = __eqdf2((int)((ulonglong)as_double >> 0x20),(int)as_double);
    is_exact = cmp_rc == 0;
  }
  else {
    is_exact = false;
  }
  return is_exact;
}


