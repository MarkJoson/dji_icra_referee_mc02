extern void dbgv(const char*,unsigned);
/* 00444720 check_auto_test_system */

/* Autotest module table layout and limits. */
#define k_autotest_case_stride 0x30 /* case descriptor bytes */
#define k_autotest_obs_stride 0x10 /* observable descriptor bytes */
#define k_autotest_mod_info_stride 0x10 /* module info record bytes */
#define k_autotest_module_max 0x1e /* module info slots (and final-pass inner bound) */
#define k_autotest_module_type_max 0x33 /* module type ids must be below this */
#define k_autotest_name_max 0x100 /* module name length bound */
#define k_autotest_case_name_max 0xff /* case name length bound */
#define k_autotest_case_cnt_off 0x14 /* test descriptor case count (u16) */
#define k_autotest_obs_cnt_off 0x16 /* test descriptor observable count (u16) */
#define k_autotest_type_unset (-1) /* type byte meaning "unset" */
#define k_autotest_bitmap_shift 3 /* enabled-bitmap byte index shift */
#define k_autotest_bitmap_mask 7 /* enabled-bitmap bit mask */
#define k_autotest_status_ok 1 /* module status: passed */
#define k_autotest_status_fail 2 /* module status: failed */

void check_auto_test_system(void)

{
  char cur_status; /* current module status byte in final pass (was cVar1) */
  ushort group_count; /* case/observable count of the current test (was uVar2) */
  bool prev_type_set; /* previous duplicate case had a concrete type (was bVar3) */
  bool prev_str_type_set; /* previous duplicate case had a concrete string type (was bVar4) */
  bool type_set; /* current case concrete-type flag (was bVar5) */
  size_t name_len; /* strlen result (was sVar6) */
  int tab_base; /* case/observable record array base or check result (was iVar7) */
  int check_rc; /* strcmp/check return code or observable record pointer (was iVar8) */
  byte *p_bitmap_byte; /* enabled-mark bitmap byte (was pbVar9) */
  int cmp_rc; /* strcmp result in observable scan (was iVar10) */
  int test_desc; /* test descriptor pointer; byte offset in final pass (was iVar11) */
  char *module_name; /* module name under test (was __s1) */
  char *other_module_name; /* candidate duplicate module name (was __s2) */
  int item_rec; /* case/observable record pointer or check result (was iVar12) */
  int_u *p_module_info; /* current module info record (was piVar13) */
  undefined4 *p_test_desc; /* current test descriptor (was puVar14) */
  undefined4 *p_test_slot; /* test table slot cursor (was puVar15) */
  uint group_start; /* group start index; module index in final pass (was uVar16) */
  char *p_name; /* case name; module status byte cursor in final pass (was pcVar17) */
  int_u *p_case; /* case descriptor (was piVar18) */
  uint obs_scan; /* observable scan index (was uVar19) */
  uint scan_idx; /* duplicate-scan index / module index (was uVar20) */
  undefined4 has_value; /* autotest_case_check value-present flag (was uVar21) */
  
  do {
    p_test_slot = &g_autotest_test_tab;
    p_module_info = &g_autotest_module_info_tab;
    p_test_desc = (undefined4 *)*p_test_slot;
    if (p_test_desc != (undefined4 *)0x0) {
      *p_module_info = (int)p_test_desc;
      *(undefined2 *)(p_module_info + 1) = 0;
      *(undefined2 *)((int)p_module_info + 6) = 0;
      if (((char *)*p_test_desc != (char *)0x0) && (name_len = strlen((char *)*p_test_desc), name_len < k_autotest_name_max)) {
        test_desc = p_test_desc[1];
        if (*(short_u *)(p_test_desc + 5) == 0) {
          if ((test_desc == 0) && (p_test_desc[3] == 0)) {
LAB_004447e8:
            tab_base = p_test_desc[2];
            if (*(short_u *)((int)p_test_desc + k_autotest_obs_cnt_off) == 0) {
              if ((tab_base == 0) && (p_test_desc[4] == 0)) {
LAB_00444830:
                if (((test_desc != 0) || (tab_base != 0)) && (group_start = 0, *(byte *)(p_test_desc + 6) < k_autotest_module_type_max))
                {
                  while( true ) {
                    test_desc = *p_module_info;
                    group_count = *(ushort *)(test_desc + k_autotest_case_cnt_off);
                    if (group_count <= group_start) break;
                    tab_base = *(int_u *)(test_desc + 4);
                    p_case = (int_u *)(tab_base + group_start * k_autotest_case_stride);
                    p_name = (char *)p_case[1];
                    if (p_name == (char *)0x0) goto LAB_00444b98;
                    name_len = strlen(p_name);
                    scan_idx = 0;
                    if (k_autotest_case_name_max < name_len) goto LAB_00444b98;
                    item_rec = tab_base;
                    for (; scan_idx != group_start; scan_idx = scan_idx + 1 & 0xffff) {
                      if ((((int)(uint)*(byte *)(*(int_u *)(test_desc + 0xc) + (scan_idx >> k_autotest_bitmap_shift)) >>
                            (scan_idx & k_autotest_bitmap_mask) & 1U) != 0) &&
                         (check_rc = strcmp(*(char **)(item_rec + 4),p_name), check_rc == 0))
                      goto LAB_00444b98;
                      item_rec = item_rec + k_autotest_case_stride;
                    }
                    has_value = 1;
                    if (((*p_case == 0) && (p_case[2] != 0)) && (has_value = 0, p_case[10] == 0))
                    goto LAB_00444b98;
                    item_rec = autotest_case_check(p_case,has_value);
                    scan_idx = group_start + 1;
                    if (item_rec == 0) goto LAB_00444b98;
                    prev_type_set = *(char *)(p_case + 3) == k_autotest_type_unset;
                    prev_str_type_set = *(char *)(p_case + 8) == k_autotest_type_unset;
                    while (scan_idx = scan_idx & 0xffff, scan_idx != group_count) {
                      item_rec = tab_base + scan_idx * k_autotest_case_stride;
                      if (*(char **)(item_rec + 4) == (char *)0x0) goto LAB_00444b98;
                      check_rc = strcmp(p_name,*(char **)(item_rec + 4));
                      if (check_rc != 0) break;
                      check_rc = autotest_case_check(item_rec,has_value);
                      if (check_rc == 0) goto LAB_00444b98;
                      if (*(char *)(item_rec + 0xc) == k_autotest_type_unset) {
                        type_set = true;
                      }
                      else {
                        type_set = false;
                        if (prev_type_set) goto LAB_00444b98;
                      }
                      prev_type_set = type_set;
                      if (*(char *)(item_rec + 0x20) == k_autotest_type_unset) {
                        prev_str_type_set = true;
                        scan_idx = scan_idx + 1;
                      }
                      else {
                        if (prev_str_type_set) goto LAB_00444b98;
                        scan_idx = scan_idx + 1;
                        prev_str_type_set = false;
                      }
                    }
                    *(short_u *)(p_module_info + 1) = *(short_u *)(p_module_info + 1) + 1;
                    p_bitmap_byte = (byte *)(*(int_u *)(test_desc + 0xc) + (group_start >> k_autotest_bitmap_shift));
                    *p_bitmap_byte = (byte)(1 << (group_start & k_autotest_bitmap_mask)) | *p_bitmap_byte;
                    group_start = scan_idx;
                  }
                  group_start = 0;
                  while( true ) {
                    test_desc = *p_module_info;
                    group_count = *(ushort *)(test_desc + k_autotest_obs_cnt_off);
                    if (group_count <= group_start) break;
                    item_rec = *(int_u *)(test_desc + 8);
                    check_rc = item_rec + group_start * k_autotest_obs_stride;
                    tab_base = autotest_observable_check(check_rc);
                    if (tab_base == 0) goto LAB_00444b98;
                    tab_base = item_rec;
                    for (scan_idx = 0; obs_scan = group_start, scan_idx != group_start; scan_idx = scan_idx + 1 & 0xffff
                        ) {
                      if ((((int)(uint)*(byte *)(*(int_u *)(test_desc + 0x10) + (scan_idx >> k_autotest_bitmap_shift)) >>
                            (scan_idx & k_autotest_bitmap_mask) & 1U) != 0) &&
                         (cmp_rc = strcmp(*(char **)(tab_base + 4),*(char **)(check_rc + 4)), cmp_rc == 0)
                         ) goto LAB_00444b98;
                      tab_base = tab_base + k_autotest_obs_stride;
                    }
                    while( true ) {
                      obs_scan = obs_scan + 1 & 0xffff;
                      if (obs_scan == group_count) break;
                      tab_base = item_rec + obs_scan * k_autotest_obs_stride;
                      p_name = *(char **)(tab_base + 4);
                      if (p_name == (char *)0x0) goto LAB_00444b98;
                      cmp_rc = strcmp(*(char **)(check_rc + 4),p_name);
                      if (cmp_rc != 0) break;
                      tab_base = autotest_observable_check(tab_base);
                      if (tab_base == 0) goto LAB_00444b98;
                    }
                    *(short_u *)((int)p_module_info + 6) = *(short_u *)((int)p_module_info + 6) + 1;
                    p_bitmap_byte = (byte *)(*(int_u *)(test_desc + 0x10) + (group_start >> k_autotest_bitmap_shift));
                    *p_bitmap_byte = (byte)(1 << (group_start & k_autotest_bitmap_mask)) | *p_bitmap_byte;
                    group_start = obs_scan;
                  }
                  *(undefined1 *)(p_module_info + 2) = k_autotest_status_ok;
                  *(undefined1 *)((int)p_module_info + 9) = *(undefined1 *)(p_test_desc + 6);
                  g_autotest_module_ok_cnt = g_autotest_module_ok_cnt + 1;
                  goto LAB_00444bb0;
                }
              }
            }
            else if ((tab_base != 0) && (p_test_desc[4] != 0)) goto LAB_00444830;
          }
        }
        else if ((test_desc != 0) && (p_test_desc[3] != 0)) goto LAB_004447e8;
      }
LAB_00444b98:
      g_autotest_module_fail_cnt = g_autotest_module_fail_cnt + 1;
      *(undefined1 *)(p_module_info + 2) = k_autotest_status_fail;
    }
LAB_00444bb0:
    p_test_slot = p_test_slot + 1;
    p_module_info = p_module_info + 4;
    if (p_test_slot == &g_autotest_mode) {
      p_name = &g_autotest_module_status_tab;
      group_start = 1;
      do {
        if (*p_name != '\0') {
          for (scan_idx = group_start; scan_idx != k_autotest_module_max; scan_idx = scan_idx + 1 & 0xffff) {
            test_desc = scan_idx * k_autotest_mod_info_stride;
            if (((((&g_autotest_module_status_tab)[test_desc] != '\0') &&
                 ((cur_status = *p_name, cur_status == '\x01' || ((&g_autotest_module_status_tab)[test_desc] == '\x01')))) &&
                (*(undefined4 **)(p_name + -8) != (undefined4 *)0x0)) &&
               ((((undefined4 *)(&g_autotest_module_info_tab)[scan_idx * 4] != (undefined4 *)0x0 &&
                 (module_name = (char *)**(undefined4 **)(p_name + -8), module_name != (char *)0x0)) &&
                ((other_module_name = *(char **)(&g_autotest_module_info_tab)[scan_idx * 4], other_module_name != (char *)0x0 &&
                 (tab_base = strcmp(module_name,other_module_name), tab_base == 0)))))) {
              if (cur_status == '\x01') {
                *p_name = '\x02';
                g_autotest_module_ok_cnt = g_autotest_module_ok_cnt + -1;
                g_autotest_module_fail_cnt = g_autotest_module_fail_cnt + 1;
              }
              if ((&g_autotest_module_status_tab)[test_desc] == '\x01') {
                (&g_autotest_module_status_tab)[test_desc] = k_autotest_status_fail;
                g_autotest_module_ok_cnt = g_autotest_module_ok_cnt + -1;
                g_autotest_module_fail_cnt = g_autotest_module_fail_cnt + 1;
              }
            }
          }
        }
        group_start = group_start + 1 & 0xffff;
        p_name = p_name + k_autotest_mod_info_stride;
      } while (group_start != 0x1f);
      return;
    }
  } while( true );
}


