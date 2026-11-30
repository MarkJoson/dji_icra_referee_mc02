/* 0042def0 armor_cpuid_to_hex (was FUN_0042def0) */
void armor_cpuid_to_hex(int hex_out,int cpuid_bytes) __asm__("FUN_0042def0");
void armor_cpuid_to_hex(int hex_out,int cpuid_bytes)

{
  int sprintf_ret;
  int byte_idx;
  uint out_off;
  
  byte_idx = 0;
  out_off = 0;
  do {
    sprintf_ret = sprintf((char *)(hex_out + out_off),"%x",(uint)*(byte *)(cpuid_bytes + byte_idx));
    byte_idx = byte_idx + 1;
    out_off = out_off + sprintf_ret & 0xffff;
  } while (byte_idx != 0xc);
  return;
}


