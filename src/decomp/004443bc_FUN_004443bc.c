/* 004443bc FUN_004443bc (added from Ghidra) */

bool FUN_004443bc(void)

{
  bool is_exact;
  int cmp_rc;
  undefined8 as_double;
  
  /* Check that double -> integer -> double round-trips exactly (soft-float helpers). */
  as_double = __fixdfdi();
  as_double = __floatdidf((int)((ulonglong)as_double >> 0x20),(int)as_double);
  cmp_rc = __eqdf2((int)((ulonglong)as_double >> 0x20),(int)as_double);
  if (cmp_rc == 0) {
    as_double = __fixdfdi();
    as_double = __floatdidf((int)((ulonglong)as_double >> 0x20),(int)as_double);
    cmp_rc = __eqdf2((int)((ulonglong)as_double >> 0x20),(int)as_double);
    is_exact = cmp_rc == 0;
  }
  else {
    is_exact = false;
  }
  return is_exact;
}


