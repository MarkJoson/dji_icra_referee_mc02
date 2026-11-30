/* 004428a0 module_state_errno_init */

#define k_mse_entry_count 0x21 /* number of errno table entries */
#define k_mse_tab_size 0x4100 /* serialized errno string table size */
#define k_mse_line_size 0x80 /* fgets line buffer bound */
#define k_mse_name_max 0x40 /* max error-name length stored per entry */
#define k_mse_entry_stride 0x41 /* code byte + 64-byte name per entry */
#define k_mse_str_tab_end 0x1897861 /* end address of the errno string table */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void module_state_errno_init(void)

{ extern void dbgv(const char*,unsigned); unsigned exp_ra;
  FILE *fp;
  char *p_token;
  int errno_code;
  size_t name_len;
  size_t copy_len;
  undefined *p_entry;
  undefined *p_next_entry;
  char line_buf [132];
  
  { __asm__ volatile("move %0,$31":"=r"(exp_ra)); }
  /* Load the module-state errno CSV: one byte code plus up to 64 chars of text per entry. */
  memset(&g_module_state_errno_code_tab,0xff,k_mse_entry_count);
  _module_state_errno_fault = 0;
  g_module_state_errno_fault_flags = 0;
  g_module_state_errno_fault_mask_hi = 0;
  g_module_state_errno_fault_mask_lo = 0;
  fp = fopen("/etc/robomaster/config/module_state_errno.csv","r");
  if (fp == (FILE *)0x0) {
    fputs("failed to open file for reading\n",stderr);
    g_module_state_errno_loaded = 0xffffffff;
    { unsigned r; __asm__ volatile("lw %0,204($30)":"=r"(r)); if(r!=exp_ra) dbgv("mse_mid",r); }
  }
  else {
    memset(&g_module_state_errno_tab,0,k_mse_tab_size);
    p_entry = &g_module_state_errno_str_tab;
    do {
      p_token = fgets(line_buf,k_mse_line_size,fp);
      if (p_token == (char *)0x0) break;
      p_token = strtok(line_buf,",");
      errno_code = atoi(p_token);
      p_token = strtok((char *)0x0,",");
      p_entry[-1] = (char)errno_code;
      name_len = strlen(p_token);
      copy_len = k_mse_name_max;
      if ((name_len & 0xff) < k_mse_name_max) {
        copy_len = name_len & 0xff;
      }
      p_next_entry = p_entry + k_mse_entry_stride;
      memcpy(p_entry,p_token,copy_len);
      p_entry = p_next_entry;
    } while (p_next_entry != (undefined *)k_mse_str_tab_end);
    fclose(fp);
    g_module_state_errno_loaded = 0;
  }
  { unsigned r; __asm__ volatile("lw %0,204($30)":"=r"(r)); if(r!=exp_ra){ dbgv("mse_chg",r); dbgv("mse_exp",exp_ra);} }
  return;
}


