/* 00444550 autotest_case_check (was FUN_00444550) */

#define k_autotest_name_max 0x1e /* max observable name length */
#define k_autotest_type_unset (-1) /* type byte meaning "unset" */
bool autotest_case_check(int_u *case_desc,int has_value) __asm__("FUN_00444550");
bool autotest_case_check(int_u *case_desc,int has_value)

{
  char str_value_type;
  int check_rc;
  size_t str_len;
  char *str_value;
  
  if (has_value == 0) {
    if (*case_desc != 0) {
      return false;
    }
    if (case_desc[2] == 0) goto LAB_0044459c;
  }
  else if (*case_desc == 0) {
    if (case_desc[2] != 0) {
      return false;
    }
LAB_0044459c:
    if (*(char *)(case_desc + 3) != k_autotest_type_unset) {
      return false;
    }
    goto LAB_004445d4;
  }
  /* Validate the case descriptor: presence/absence, numeric range, and string field lengths. */
  check_rc = autotest_case_value_check(case_desc);
  if (check_rc == 0) {
    return false;
  }
LAB_004445d4:
  str_value_type = *(char *)(case_desc + 8);
  str_value = (char *)case_desc[9];
  if (str_value_type == k_autotest_type_unset) {
    if (str_value != (char *)0x0) {
      return false;
    }
  }
  else {
    if (str_value == (char *)0x0) {
      return false;
    }
    str_len = strlen(str_value);
    if (k_autotest_name_max < str_len) {
      return false;
    }
  }
  return *(char *)(case_desc + 3) != k_autotest_type_unset || str_value_type != k_autotest_type_unset;
}


