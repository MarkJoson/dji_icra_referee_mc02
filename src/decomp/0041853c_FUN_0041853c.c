/* 0041853c read_version_module_info_handle (was FUN_0041853c) */
#define k_ui_module_id_mask 0x1f
void read_version_module_info_handle(undefined4 ctx,int packet,int msg_size) __asm__("FUN_0041853c");
void read_version_module_info_handle(undefined4 ctx,int packet,int msg_size) /* ctx: unused, packet: module info, msg_size: message size */

{
  uint sn_raw; /* serial number, network order */
  uint module_id; /* module id from packet */
  
  printf("@@ type:%d id:%d msgSize:%d\r\n",(uint)*(byte *)(packet + 8),
         *(byte *)(packet + 9) & k_ui_module_id_mask,msg_size);
  if ((*(byte *)(packet + 8) == g_ui_read_version_module_type) &&
     (module_id = *(byte *)(packet + 9) & k_ui_module_id_mask, module_id < 0x10)) {
    sn_raw = *(uint *)(packet + 0x13);
    (&g_ui_read_version_table)[module_id] =
         sn_raw << 0x18 | sn_raw >> 0x18 | sn_raw >> 8 & 0xff00 | (sn_raw & 0xff00) << 8;
  }
  return;
}


