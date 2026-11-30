/* 00430fec Shooter_HeatCD */

undefined4 Shooter_HeatCD(uint shooter_id,char double_cd)

{
  undefined4 hurt_flags;
  int cmp_result;
  undefined4 heat_ratio_f;
  int tab_offset;
  undefined4 heat_f;
  
  shooter_id = shooter_id & 0xff;
  tab_offset = shooter_id * 0x24;
  if (0 < *(short_u *)(&g_shooter_heat_threshold_tab + tab_offset)) {
    heat_f = *(undefined4 *)(&g_shooter_heat_tab + tab_offset);
    hurt_flags = __floatsisf();
    cmp_result = __gtsf2(heat_f,hurt_flags);
    if (0 < cmp_result) {
      heat_f = __subsf3(heat_f,hurt_flags);
      hurt_flags = 2;
      heat_f = __mulsf3(heat_f,k_power_mgr_scale_0_1);
      heat_f = __divsf3(heat_f,k_shooter_heat_div_2_5);
      *(undefined4 *)(&g_shooter_hurt_tab + tab_offset) = heat_f;
      goto LAB_0043109c;
    }
  }
  hurt_flags = 0;
LAB_0043109c:
  tab_offset = shooter_id * 0x24;
  if (double_cd == '\0') {
    heat_f = __floatunsisf(*(undefined2 *)(&g_shooter_heat_cd_tab + tab_offset));
  }
  else {
    heat_f = __floatunsisf(*(undefined2 *)(&g_shooter_heat_cd_tab + tab_offset));
    heat_f = __addsf3(heat_f,heat_f);
  }
  heat_ratio_f = __floatsisf((&g_shooter_heat_ratio_tab)[tab_offset]);
  heat_f = __divsf3(heat_f,heat_ratio_f);
  heat_f = __subsf3(*(undefined4 *)(&g_shooter_heat_tab + tab_offset),heat_f);
  *(undefined4 *)(&g_shooter_heat_tab + tab_offset) = heat_f;
  tab_offset = __ltsf2(*(undefined4 *)(&g_shooter_heat_tab + shooter_id * 0x24),0);
  if (tab_offset < 0) {
    *(undefined4 *)(&g_shooter_heat_tab + shooter_id * 0x24) = 0;
  }
  return hurt_flags;
}


