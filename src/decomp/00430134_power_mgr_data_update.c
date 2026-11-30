/* 00430134 power_mgr_data_update */

void power_mgr_data_update(uint raw_payload)

{
  uint align_off;
  uint align_tail;
  undefined4 voltage0;
  undefined4 current0;
  undefined4 power0;
  undefined4 power_buffer0;
  undefined4 voltage1;
  undefined4 current1;
  undefined4 power1;
  undefined4 power_buffer1;
  undefined4 voltage2;
  undefined4 current2;
  undefined4 power2;
  
  /* Payload: one big-endian float per field; each channel has voltage,
     current, power and power buffer at consecutive offsets. */
  if (raw_payload != 0) {
    align_off = raw_payload & 3;
    align_tail = raw_payload + 3 & 3;
    voltage0 = HOST_ENDIAN_FLOAT((*(int_u *)(raw_payload - align_off) << align_off * 8 |
                              raw_payload & 0xffffffffU >> (4 - align_off) * 8) & -1 << (align_tail + 1) * 8 |
                              *(uint *)((raw_payload + 3) - align_tail) >> (3 - align_tail) * 8);
    current0 = HOST_ENDIAN_FLOAT(*(undefined4 *)(raw_payload + 4));
    power0 = HOST_ENDIAN_FLOAT(*(undefined4 *)(raw_payload + 8));
    power_buffer0 = HOST_ENDIAN_FLOAT(*(undefined4 *)(raw_payload + 0xc));
    voltage1 = HOST_ENDIAN_FLOAT(*(undefined4 *)(raw_payload + 0x10));
    current1 = HOST_ENDIAN_FLOAT(*(undefined4 *)(raw_payload + 0x14));
    power1 = HOST_ENDIAN_FLOAT(*(undefined4 *)(raw_payload + 0x18));
    power_buffer1 = HOST_ENDIAN_FLOAT(*(undefined4 *)(raw_payload + 0x1c));
    voltage2 = HOST_ENDIAN_FLOAT(*(undefined4 *)(raw_payload + 0x20));
    current2 = HOST_ENDIAN_FLOAT(*(undefined4 *)(raw_payload + 0x24));
    power2 = HOST_ENDIAN_FLOAT(*(undefined4 *)(raw_payload + 0x28));
    g_power_mgr_power_buffer2 = HOST_ENDIAN_FLOAT(*(undefined4 *)(raw_payload + 0x2c));
    g_power_mgr_voltage0 = voltage0;
    g_power_mgr_current0 = current0;
    g_power_mgr_power0 = power0;
    g_power_mgr_power_buffer0 = power_buffer0;
    g_power_mgr_voltage1 = voltage1;
    g_power_mgr_current1 = current1;
    g_power_mgr_power1 = power1;
    g_power_mgr_power_buffer1 = power_buffer1;
    g_power_mgr_voltage2 = voltage2;
    g_power_mgr_current2 = current2;
    g_power_mgr_power2 = power2;
  }
  return;
}


