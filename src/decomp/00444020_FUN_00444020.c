/* 00444020 autotest_case_value_check (was FUN_00444020) */

#define k_autotest_name_max 0x1e /* max observable name length */
#define k_autotest_type_none 0xff /* type 0xff disables the check */
#define k_autotest_type_max 10 /* highest observable type id (10 aliases u8) */
undefined4 autotest_case_value_check(int case_desc) __asm__("FUN_00444020");
undefined4 autotest_case_value_check(int case_desc)

{
  size_t name_len;
  int cmp_rc;
  undefined4 low_min_lo;
  undefined4 low_min_hi;
  undefined4 bound_hi_word0;
  undefined4 bound_hi_word1;
  undefined4 bound_lo_word0;
  undefined4 bound_lo_word1;
  undefined4 high_max_lo;
  undefined4 high_max_hi;
  uint type_id;
  
  if (*(char **)(case_desc + 8) == (char *)0x0) {
    return 0;
  }
  /* Validate an observable value against the type's numeric range, then dispatch to the encoder table. */
  name_len = strlen(*(char **)(case_desc + 8));
  if (k_autotest_name_max < name_len) {
    return 0;
  }
  type_id = (uint)*(byte *)(case_desc + 0xc);
  if (type_id == k_autotest_type_none) {
    return 0;
  }
  bound_lo_word1 = *(undefined4 *)(case_desc + 0x14);
  bound_lo_word0 = *(undefined4 *)(case_desc + 0x10);
  bound_hi_word1 = *(undefined4 *)(case_desc + 0x1c);
  bound_hi_word0 = *(undefined4 *)(case_desc + 0x18);
  cmp_rc = __gtdf2(bound_lo_word0,bound_lo_word1,bound_hi_word0,bound_hi_word1);
  if (0 < cmp_rc) {
    return 0;
  }
  switch(type_id) {
  case 0:
  case k_autotest_type_max:
    high_max_lo = k_autotest_obs_u8_max_hi;
    high_max_hi = k_autotest_obs_u8_max_lo;
    break;
  case 1:
    high_max_lo = k_autotest_obs_u16_max_hi;
    high_max_hi = k_autotest_obs_u16_max_lo;
    break;
  case 2:
    high_max_lo = k_autotest_obs_u32_max_hi;
    high_max_hi = k_autotest_obs_u32_max_lo;
    break;
  case 3:
    high_max_lo = k_autotest_obs_u64_max_hi;
    high_max_hi = k_autotest_obs_u64_max_lo;
    break;
  case 4:
    low_min_lo = k_autotest_obs_i8_min_hi;
    low_min_hi = k_autotest_obs_i8_min_lo;
    high_max_lo = k_autotest_obs_i8_max_hi;
    high_max_hi = k_autotest_obs_i8_max_lo;
    goto LAB_004441bc;
  case 5:
    low_min_lo = k_autotest_obs_i16_min_hi;
    low_min_hi = k_autotest_obs_i16_min_lo;
    high_max_lo = k_autotest_obs_i16_max_hi;
    high_max_hi = k_autotest_obs_i16_max_lo;
    goto LAB_004441bc;
  case 6:
  case 8:
    low_min_lo = k_autotest_obs_i32_min_hi;
    low_min_hi = k_autotest_obs_i32_min_lo;
    high_max_lo = k_autotest_obs_i32_max_hi;
    high_max_hi = k_autotest_obs_i32_max_lo;
    goto LAB_004441bc;
  case 7:
  case 9:
    low_min_lo = k_autotest_obs_i64_min_hi;
    low_min_hi = k_autotest_obs_i64_min_lo;
    high_max_lo = k_autotest_obs_i64_max_hi;
    high_max_hi = k_autotest_obs_i64_max_lo;
    goto LAB_004441bc;
  default:
    high_max_lo = 0;
    high_max_hi = 0;
  }
  low_min_lo = 0;
  low_min_hi = 0;
LAB_004441bc:
  cmp_rc = __ltdf2(bound_lo_word0,bound_lo_word1,low_min_lo,low_min_hi);
  if (((cmp_rc < 0) || (cmp_rc = __gtdf2(bound_hi_word0,bound_hi_word1,high_max_lo,high_max_hi), 0 < cmp_rc)) || (k_autotest_type_max < type_id)) {
    return 0;
  }
                    /* WARNING: Could not emulate address calculation at 0x004441fc */
                    /* WARNING: Treating indirect jump as call */
  bound_hi_word0 = (*(code *)(&p_autotest_observable_encode_table)[type_id])();
  return bound_hi_word0;
}


