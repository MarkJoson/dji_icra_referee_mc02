/* 00412330 sysparam_init */

void sysparam_init(void)

{ extern void dbgv(const char*,unsigned); unsigned exp_ra;
  int iVar1;
  unsigned char __pad16[16]; unsigned char __frame[56];
#define local_40 (*( undefined4 * )( __frame + 0 ))
#define local_3c (*( undefined4 * )( __frame + 4 ))

  { __asm__ volatile("move %0,$31":"=r"(exp_ra)); }
  { unsigned r; __asm__ volatile("lw %0,140($30)":"=r"(r)); dbgv("sp_entry",r); dbgv("sp_exp0",exp_ra); }
  iVar1 = param_read(0,1,&DAT_0048a84c); { unsigned r; __asm__ volatile("lw %0,140($30)":"=r"(r)); dbgv("sp_a",r); }
  if (iVar1 < 0) {
    memset(&DAT_0048a84c,0,0x54);
    DAT_0048a84c = 0x18;
    DAT_0048a858 = 7;
    DAT_0048a85c = 1;
    DAT_0048a85d = 1;
    DAT_0048a85e = 1;
    memcpy(&DAT_0048a861,"uNkNoWn1297nxiFwp2Lk",0x15); { unsigned r; __asm__ volatile("lw %0,140($30)":"=r"(r)); dbgv("sp_b",r); }
    DAT_0048a876 = 0;
    DAT_0048a877 = 0;
    DAT_0048a878 = 0;
    DAT_0048a880 = 1;
    DAT_0048a881 = 0xe409ff5d;
    DAT_0048a848 = '\x01';
    DAT_0048a885 = 1;
  }
  if ((DAT_0048a84c != -0xdc5904f) && (DAT_0048a858 != 7)) { { unsigned r; __asm__ volatile("lw %0,140($30)":"=r"(r)); dbgv("sp_c",r); }
    memset(&DAT_0048a84c,0,0x54);
    DAT_0048a858 = 7;
    DAT_0048a85c = 1;
    DAT_0048a85d = 1;
    DAT_0048a85e = 1;
    DAT_0048a84c = 0x18;
    memcpy(&DAT_0048a861,"uNkNoWn1297nxiFwp2Lk",0x15);
    DAT_0048a876 = 0;
    DAT_0048a877 = 0;
    DAT_0048a878 = 0;
    DAT_0048a880 = 1;
    DAT_0048a881 = 0xe409ff5d;
    DAT_0048a885 = 1;
    iVar1 = param_dalete_all(0);
    if (iVar1 != -1) {
      DAT_0048a848 = '\x01';
    }
  }
  memset(&local_40,0,0x28); { unsigned r; __asm__ volatile("lw %0,140($30)":"=r"(r)); dbgv("sp_d",r); }
  iVar1 = file_fread("/etc/robomaster/config/loader_param",&local_40,10,0);
  if (iVar1 < 1) {
    DAT_0048a854 = 0xffffffff;
    DAT_0048a850 = 0xffffffff;
  }
  else {
    DAT_0048a854 = local_3c;
    DAT_0048a850 = local_40;
  }
  if (DAT_0048a848 != '\0') {
    param_write(0,1,&DAT_0048a84c,0x54);
  }
  param_read(0,0xd,&factory_param); { unsigned r; __asm__ volatile("lw %0,140($30)":"=r"(r)); dbgv("sp_e",r); }
  if (factory_param != 0x7e5) {
    factory_param = 0x7e5;
    DAT_0048a7c6 = 1;
    param_write(0,0xd,&factory_param,4);
  }
  pthread_mutex_init((pthread_mutex_t *)&DAT_0048a830,(pthread_mutexattr_t *)0x0); { unsigned r; __asm__ volatile("lw %0,140($30)":"=r"(r)); dbgv("sp_f",r); }
  { unsigned r; __asm__ volatile("lw %0,140($30)":"=r"(r)); dbgv("sp_slot",r); dbgv("sp_exp",exp_ra); }
  return;
}


