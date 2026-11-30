/* 0042df74 armor_cpuid_format_scratch (was FUN_0042df74) */
void armor_cpuid_format_scratch(undefined4 cpuid) __asm__("FUN_0042df74");
void armor_cpuid_format_scratch(undefined4 cpuid)

{
  undefined1 hex_buf [132];
  
  armor_cpuid_to_hex(hex_buf,cpuid);
  return;
}


