/* 00412330 sysparam_init */

void sysparam_init(void)

{
  int iVar1;
  undefined4 local_40;
  undefined4 local_3c;
  
  iVar1 = param_read(0,1,&DAT_0048a84c);
  if (iVar1 < 0) {
    memset(&DAT_0048a84c,0,0x54);
    DAT_0048a84c = 0x18;
    DAT_0048a858 = 7;
    DAT_0048a85c = 1;
    DAT_0048a85d = 1;
    DAT_0048a85e = 1;
    memcpy(&DAT_0048a861,"uNkNoWn1297nxiFwp2Lk",0x15);
    DAT_0048a876 = 0;
    DAT_0048a877 = 0;
    DAT_0048a878 = 0;
    DAT_0048a880 = 1;
    DAT_0048a881 = 0xe409ff5d;
    DAT_0048a848 = '\x01';
    DAT_0048a885 = 1;
  }
  if ((DAT_0048a84c != -0xdc5904f) && (DAT_0048a858 != 7)) {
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
  memset(&local_40,0,0x28);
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
  param_read(0,0xd,&factory_param);
  if (factory_param != 0x7e5) {
    factory_param = 0x7e5;
    DAT_0048a7c6 = 1;
    param_write(0,0xd,&factory_param,4);
  }
  pthread_mutex_init((pthread_mutex_t *)&DAT_0048a830,(pthread_mutexattr_t *)0x0);
  return;
}


