/* 0042df98 armor_acq_id */
#define k_armor_cpuid_entry_size 0xe
#define k_armor_cpuid_len 0xc

void armor_acq_id(undefined4 unused,int pkt)

{
  byte cpuid_len;
  bool is_new;
  undefined **p_next;
  uint hdr_word;
  int memcmp_ret;
  uint work_u;
  undefined4 *new_node;
  ushort module_id;
  undefined **p_node;
  uint hdr_be;
  undefined **p_prev;
  uint acq_cnt;
  undefined *p_acq_entry;
  undefined1 crc_input [8];
  undefined1 pkt_body [4];
  unsigned char __pad16[16]; unsigned char __frame[16];
/* crc_rx is the CRC byte carried by the packet; crc_input is
   the stored cpuid followed by the new bytes over which the CRC is checked. */
#define crc_rx (*( byte * )( __frame + 0 ))
  hdr_word = *(uint *)(pkt + 0x13);
  cpuid_len = *(byte *)(pkt + 0x17);
  hdr_be = hdr_word << 0x18 | (hdr_word & 0xff00) << 8;
  is_new = true;
  p_next = *(undefined ***)p_armor_mon_list;
  p_prev = (undefined **)p_armor_mon_list;
  do {
    p_node = p_next;
    module_id = (ushort)(hdr_be >> 0x12);
    if (p_prev == &p_armor_mon_list) {
      if ((is_new) && (new_node = (undefined4 *)heap_malloc(0x18), new_node != (undefined4 *)0x0)) {
        memcpy(new_node + 2,(void *)(pkt + 0x18),8);
        *(ushort *)(new_node + 5) = module_id;
        *(undefined4 **)(p_armor_mon_list + 4) = new_node;
        *new_node = p_armor_mon_list;
        new_node[1] = &p_armor_mon_list;
        p_armor_mon_list = (undefined *)new_node;
      }
      return;
    }
    if ((uint)*(ushort *)(p_prev + 5) == hdr_be >> 0x12) {
      if (hdr_word >> 0x18 == 0) {
        memcmp_ret = memcmp((void *)(pkt + 0x18),p_prev + 2,(uint)cpuid_len);
        is_new = (bool)(is_new & memcmp_ret != 0);
      }
      else if (hdr_word >> 0x18 == 1) {
        memcpy(crc_input,p_prev + 2,8);
        memcpy(pkt_body,(void *)(pkt + 0x18),(uint)cpuid_len);
        work_u = get_crc8(crc_input,k_armor_cpuid_len,0x77);
        is_new = false;
        if (crc_rx == work_u) {
          acq_cnt = (uint)g_armor_cpuid_acq_cnt;
          p_acq_entry = &g_armor_cpuid_acq_tab;
          for (work_u = 0; (int)work_u < (int)acq_cnt; work_u = work_u + 1) {
            memcmp_ret = memcmp(p_acq_entry,crc_input,k_armor_cpuid_len);
            p_acq_entry = p_acq_entry + k_armor_cpuid_entry_size;
            if (memcmp_ret == 0) {
              return;
            }
          }
          is_new = false;
          if ((work_u == acq_cnt) && (work_u < 10)) {
            memcpy(&g_armor_cpuid_acq_tab + work_u * k_armor_cpuid_entry_size,crc_input,k_armor_cpuid_len);
            g_armor_cpuid_acq_cnt = (char)work_u + 1;
            (&g_armor_cpuid_acq_id_tab)[work_u * 7] = module_id;
            armor_cpuid_format_scratch(crc_input);
          }
        }
      }
    }
    p_next = (undefined **)*p_node;
    p_prev = p_node;
  } while( true );
}


