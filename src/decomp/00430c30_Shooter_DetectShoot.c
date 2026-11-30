/* 00430c30 Shooter_DetectShoot */

/* Heat/speed/frequency tables use one 36-byte row per shooter. */
#define k_shooter_heat_row_stride 0x24

uint Shooter_DetectShoot(uint shooter_id,int shoot_state)

{
  int tab_offset;
  undefined4 heat_threshold2_f;
  int cmp_result;
  undefined4 value_f;
  undefined1 hurt_level;
  uint hurt_flags;
  uint shooter_index;
  undefined4 speed_f;
  
  /* Returned hurt_flags: bit1 = speed hurt, bit2 = overheat, bit4 = frequency hurt.
     shoot_state+2 is the remaining speed budget, +6 the frequency budget. */
  shooter_index = shooter_id & 0xff;
  tab_offset = shooter_index * k_shooter_heat_row_stride;
  heat_threshold2_f = __floatsisf((int)*(short_u *)(&g_shooter_heat_threshold_tab + tab_offset));
  heat_threshold2_f = __addsf3(heat_threshold2_f,heat_threshold2_f);
  cmp_result = __gtsf2(*(undefined4 *)(shoot_state + 2),0);
  if (cmp_result < 1) {
    return 0;
  }
  speed_f = *(undefined4 *)(&g_shooter_speed_threshold_tab + tab_offset);
  if ((shooter_id & 1) == 0) {
    value_f = __addsf3(*(undefined4 *)(&g_shooter_heat_tab + tab_offset),k_common_scale_ten_f);
    *(undefined4 *)(&g_shooter_heat_tab + tab_offset) = value_f;
    cmp_result = __gtsf2(speed_f,0);
    if (cmp_result < 1) goto LAB_00430ce0;
    value_f = *(undefined4 *)(shoot_state + 2);
    cmp_result = __gtsf2(value_f,speed_f);
    if (cmp_result < 1) goto LAB_00430ce0;
    speed_f = __subsf3(value_f,speed_f);
    *(undefined4 *)(shoot_state + 2) = speed_f;
    value_f = __floatsisf((&g_shooter_speed_thr2_tab)[tab_offset]);
    cmp_result = __gesf2(speed_f,value_f);
    if (-1 < cmp_result) {
LAB_00430df4:
      hurt_level = (&g_shooter_speed_val2_tab)[tab_offset];
      goto LAB_00430e50;
    }
    value_f = __floatsisf((&g_shooter_speed_thr1_tab)[tab_offset]);
    cmp_result = __gesf2(speed_f,value_f);
    if (-1 < cmp_result) goto LAB_00430e20;
LAB_00430e2c:
    value_f = __floatsisf((&g_shooter_speed_thr0_tab)[tab_offset]);
    cmp_result = __gtsf2(speed_f,value_f);
    if (0 < cmp_result) {
      hurt_level = (&g_shooter_speed_val0_tab)[tab_offset];
      goto LAB_00430e50;
    }
LAB_00430e5c:
    hurt_flags = 1;
  }
  else {
    value_f = __addsf3(*(undefined4 *)(&g_shooter_heat_tab + tab_offset),k_common_percent_scale_100);
    *(undefined4 *)(&g_shooter_heat_tab + tab_offset) = value_f;
    cmp_result = __gtsf2(speed_f,0);
    if (0 < cmp_result) {
      value_f = *(undefined4 *)(shoot_state + 2);
      cmp_result = __gtsf2(value_f,speed_f);
      if (0 < cmp_result) {
        speed_f = __subsf3(value_f,speed_f);
        *(undefined4 *)(shoot_state + 2) = speed_f;
        speed_f = __mulsf3(speed_f,k_common_percent_scale_100);
        speed_f = __divsf3(speed_f,*(undefined4 *)(&g_shooter_speed_threshold_tab + tab_offset));
        *(undefined4 *)(shoot_state + 2) = speed_f;
        value_f = __floatsisf((&g_shooter_speed_thr2_tab)[tab_offset]);
        cmp_result = __gtsf2(speed_f,value_f);
        if (0 < cmp_result) goto LAB_00430df4;
        value_f = __floatsisf((&g_shooter_speed_thr1_tab)[tab_offset]);
        cmp_result = __gtsf2(speed_f,value_f);
        if (cmp_result < 1) goto LAB_00430e2c;
LAB_00430e20:
        hurt_level = (&g_shooter_speed_val1_tab)[tab_offset];
LAB_00430e50:
        speed_f = __floatunsisf(hurt_level);
        *(undefined4 *)(&g_shooter_hurt_tab + tab_offset) = speed_f;
        goto LAB_00430e5c;
      }
    }
LAB_00430ce0:
    hurt_flags = 0;
  }
  cmp_result = __gtsf2(heat_threshold2_f,0);
  tab_offset = shooter_index * k_shooter_heat_row_stride;
  if (0 < cmp_result) {
    speed_f = *(undefined4 *)(&g_shooter_heat_tab + tab_offset);
    cmp_result = __gtsf2(speed_f,heat_threshold2_f);
    if (0 < cmp_result) {
      hurt_flags = hurt_flags | 2;
      value_f = __floatsisf((int)*(short_u *)(&g_shooter_heat_threshold_tab + tab_offset));
      speed_f = __subsf3(speed_f,value_f);
      speed_f = __divsf3(speed_f,k_shooter_heat_div_2_5);
      *(undefined4 *)(&g_shooter_hurt_tab + tab_offset) = speed_f;
      *(undefined4 *)(&g_shooter_heat_tab + tab_offset) = heat_threshold2_f;
    }
  }
  tab_offset = shooter_index * k_shooter_heat_row_stride;
  if (*(short_u *)(&g_shooter_freq_threshold_tab + tab_offset) < 1) {
    return hurt_flags;
  }
  speed_f = *(undefined4 *)(shoot_state + 6);
  heat_threshold2_f = __floatsisf();
  cmp_result = __gtsf2(speed_f,heat_threshold2_f);
  if (cmp_result < 1) {
    return hurt_flags;
  }
  heat_threshold2_f = __subsf3(speed_f,heat_threshold2_f);
  *(undefined4 *)(shoot_state + 6) = heat_threshold2_f;
  speed_f = __floatsisf((&g_shooter_freq_thr2_tab)[tab_offset]);
  cmp_result = __gesf2(heat_threshold2_f,speed_f);
  if (cmp_result < 0) {
    speed_f = __floatsisf((&g_shooter_freq_thr1_tab)[tab_offset]);
    cmp_result = __gesf2(heat_threshold2_f,speed_f);
    if (cmp_result < 0) {
      speed_f = __floatsisf((&g_shooter_freq_thr0_tab)[tab_offset]);
      cmp_result = __gtsf2(heat_threshold2_f,speed_f);
      if (cmp_result < 1) goto LAB_00430fac;
      hurt_level = (&g_shooter_freq_val0_tab)[tab_offset];
    }
    else {
      hurt_level = (&g_shooter_freq_val1_tab)[tab_offset];
    }
  }
  else {
    hurt_level = (&g_shooter_freq_val2_tab)[tab_offset];
  }
  heat_threshold2_f = __floatunsisf(hurt_level);
  heat_threshold2_f = __addsf3(*(undefined4 *)(&g_shooter_hurt_tab + tab_offset),heat_threshold2_f);
  *(undefined4 *)(&g_shooter_hurt_tab + tab_offset) = heat_threshold2_f;
LAB_00430fac:
  return hurt_flags | 4;
}


