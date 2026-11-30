/* 00444648 autotest_observable_check (was FUN_00444648) */

#define k_autotest_obs_name_len 0x1f /* observable name length bound */
#define k_autotest_obs_value_len 0x100 /* observable value length bound */
#define k_autotest_type_unset (-1) /* type byte meaning "unset" */
bool autotest_observable_check(int_u *obs) __asm__("FUN_00444648");
bool autotest_observable_check(int_u *obs)

{
  size_t name_len;
  bool valid;
  
  /* An observable is valid when name/value are non-null, short enough, and typed. */
  if ((*obs == 0) || ((char *)obs[2] == (char *)0x0)) {
    valid = false;
  }
  else {
    valid = false;
    name_len = strlen((char *)obs[2]);
    if (((name_len < k_autotest_obs_name_len) && ((char *)obs[1] != (char *)0x0)) &&
       (name_len = strlen((char *)obs[1]), name_len < k_autotest_obs_value_len)) {
      valid = *(char *)(obs + 3) != k_autotest_type_unset;
    }
  }
  return valid;
}


