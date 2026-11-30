/* 00418904 menu_get_ext_mon_info_handle */

#define k_ui_ext_mon_entry_stride 0x15
void menu_get_ext_mon_info_handle(undefined4 ctx,int packet) /* ctx: unused, packet: extended module info packet */

{
  undefined1 version_byte; /* module version byte */
  int entry_idx; /* entry index, reused as byte offset */
  int next_idx; /* next entry index */
  char *table_ptr; /* entry table walker */
  char sn_buf [20]; /* module serial number buffer */
  
  strncpy(sn_buf,(char *)(packet + 0x13),0xe);
  table_ptr = &g_ui_ext_mon_info_table;
  entry_idx = 0;
  do {
    next_idx = entry_idx + 1;
    if (*table_ptr == '\0') {
      entry_idx = entry_idx * k_ui_ext_mon_entry_stride;
      memcpy((void *)((int)&g_ui_ext_mon_entry_sn + entry_idx),(void *)(packet + 0xf),0x12);
      (&g_ui_ext_mon_entry_status)[entry_idx] = *(undefined1 *)(packet + 8);
      version_byte = *(undefined1 *)(packet + 9);
      (&g_ui_ext_mon_entry_reserved)[entry_idx] = 0;
      (&g_ui_ext_mon_entry_version)[entry_idx] = version_byte;
      (&g_ui_ext_mon_info_table)[entry_idx] = 1;
      g_ui_ext_mon_info_dirty = 1;
      return;
    }
    table_ptr = table_ptr + k_ui_ext_mon_entry_stride;
    entry_idx = next_idx;
  } while (next_idx != 8);
  return;
}


