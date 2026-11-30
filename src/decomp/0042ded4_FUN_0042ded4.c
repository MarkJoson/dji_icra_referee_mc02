/* 0042ded4 armor_save_cpuid (was FUN_0042ded4) */
void armor_save_cpuid(void) __asm__("FUN_0042ded4");
void armor_save_cpuid(void)

{
  file_write("/etc/robomaster/config/armor_cpuid",&g_armor_cpuid_cnt,0x8e,0);
  return;
}


