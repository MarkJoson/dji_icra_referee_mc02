/* 0042c8c4 RobotCfgTab_Update */
#define k_work_cfg_magic 0x783a084f

undefined4 RobotCfgTab_Update(void *cfg_pkt)

{
  /* wave 2: cfg_pkt is validated (magic 0x783a084f) and byte-swapped into workCfgTab. */
  /* wave 2: stack buffers and split packet fields renamed. */
  undefined1 swap_tmp_a;
  undefined1 swap_tmp_b;
  ushort u16_tmp_a;
  ushort u16_tmp_b;
  undefined4 float_bits;
  int entry_idx;
  int next_idx;
  ushort *p_heat_entry;
  unsigned char __pad16[16]; unsigned char __frame[65296];
#define cfg_magic_word (*( uint * )( __frame + 0 ))
#define cfg_body (*( char (*)[8] )( __frame + 4 ))
#define cfg_u16_08 (*( ushort * )( __frame + 12 ))
#define cfg_u16_0a (*( ushort * )( __frame + 14 ))
#define cfg_u16_0c (*( ushort * )( __frame + 16 ))
#define cfg_u16_0e (*( ushort * )( __frame + 18 ))
#define cfg_u16_10 (*( ushort * )( __frame + 20 ))
#define cfg_u16_12 (*( ushort * )( __frame + 22 ))
#define cfg_u16_14 (*( ushort * )( __frame + 24 ))
#define cfg_u16_16 (*( ushort * )( __frame + 26 ))
#define cfg_u16_18 (*( ushort * )( __frame + 28 ))
#define cfg_heat_tab (*( ushort (*)[25] )( __frame + 46 ))
#define cfg_module_tab (*( undefined1 (*)[57] )( __frame + 96 ))
#define cfg_tail_tab (*( undefined1 (*)[3] )( __frame + 153 ))

  ushort cfg_misc_tab [90];
  
  if (cfg_pkt != (void *)0x0) {
    memcpy(&cfg_magic_word,cfg_pkt,0x147);
    if (((cfg_magic_word << 0x18 | cfg_magic_word >> 0x18 | cfg_magic_word >> 8 & 0xff00 |
         (cfg_magic_word & 0xff00) << 8) == k_work_cfg_magic) && (cfg_body[0] == '\x02')) {
      cfg_u16_08 = cfg_u16_08 >> 8 | cfg_u16_08 << 8;
      cfg_u16_0a = cfg_u16_0a >> 8 | cfg_u16_0a << 8;
      cfg_u16_0c = cfg_u16_0c >> 8 | cfg_u16_0c << 8;
      cfg_u16_0e = cfg_u16_0e >> 8 | cfg_u16_0e << 8;
      cfg_u16_10 = cfg_u16_10 >> 8 | cfg_u16_10 << 8;
      cfg_u16_12 = cfg_u16_12 >> 8 | cfg_u16_12 << 8;
      cfg_u16_14 = cfg_u16_14 >> 8 | cfg_u16_14 << 8;
      cfg_u16_16 = cfg_u16_16 >> 8 | cfg_u16_16 << 8;
      cfg_u16_18 = cfg_u16_18 >> 8 | cfg_u16_18 << 8;
      entry_idx = 0;
      p_heat_entry = cfg_heat_tab;
      do {
        float_bits = HOST_ENDIAN_FLOAT(*(undefined4 *)(cfg_heat_tab + entry_idx * 9 + -2));
        next_idx = entry_idx * 0x13;
        *(undefined4 *)(cfg_heat_tab + entry_idx * 9 + -2) = float_bits;
        *p_heat_entry = *p_heat_entry >> 8 | *p_heat_entry << 8;
        swap_tmp_a = cfg_module_tab[next_idx + 1];
        cfg_module_tab[next_idx + 1] = cfg_module_tab[next_idx];
        swap_tmp_b = cfg_module_tab[next_idx + 2];
        cfg_module_tab[next_idx] = swap_tmp_a;
        cfg_module_tab[next_idx + 2] = cfg_module_tab[next_idx + 3];
        cfg_module_tab[next_idx + 3] = swap_tmp_b;
        swap_tmp_a = cfg_module_tab[next_idx + 0x12];
        cfg_module_tab[next_idx + 0x12] = cfg_module_tab[next_idx + 0x11];
        cfg_module_tab[next_idx + 0x11] = swap_tmp_a;
        next_idx = entry_idx + 1;
        float_bits = HOST_ENDIAN_FLOAT(*(undefined4 *)(cfg_tail_tab + entry_idx * 0x12));
        *(undefined4 *)(cfg_tail_tab + entry_idx * 0x12) = float_bits;
        u16_tmp_a = cfg_misc_tab[entry_idx * 9];
        u16_tmp_b = cfg_misc_tab[entry_idx * 9 + 1];
        cfg_misc_tab[entry_idx * 9] = u16_tmp_a & 0xff00 | u16_tmp_b >> 8;
        cfg_misc_tab[entry_idx * 9 + 1] = u16_tmp_b & 0xff | u16_tmp_a << 8;
        entry_idx = next_idx;
        p_heat_entry = p_heat_entry + 9;
      } while (next_idx != 3);
      memcpy(workCfgTab,cfg_body,0x145);
      robot_cfg_update_vital_mask();
      memcpy(cfg_pkt,&cfg_magic_word,0x149);
      return 0;
    }
    g_robot_cfg_valid = 0;
  }
  return 0xffffffff;
}


