/* 0042f938 get_coredump_info */

void get_coredump_info(int_u *param_1,undefined4 *param_2)

{
  undefined4 uVar1;
  undefined4 uVar2;
  int iVar3;
  DIR *__dirp;
  dirent *pdVar4;
  char *pcVar5;
  undefined4 uVar6;
  char *__s1;
  undefined8 uVar7;
  undefined8 uVar8;
  char acStack_358 [512];
  stat sStack_158;
  stat sStack_c0;
  
  *param_1 = 0;
  *param_2 = 0;
  iVar3 = stat("/root/corefile",&sStack_c0);
  if (iVar3 == 0) {
    if ((sStack_c0.st_nlink & 0xf000) == 0x4000) {
      __dirp = opendir("/root/corefile");
      uVar2 = DAT_0044af14;
      uVar1 = DAT_0044af10;
      while( true ) {
        pdVar4 = readdir(__dirp);
        __s1 = pdVar4->d_name;
        if (pdVar4 == (dirent *)0x0) break;
        iVar3 = strcmp(__s1,".");
        if (((iVar3 != 0) && (iVar3 = strcmp(__s1,".."), iVar3 != 0)) &&
           (pcVar5 = strstr(__s1,"core"), pcVar5 != (char *)0x0)) {
          snprintf(acStack_358,0x200,"/root/corefile/%s",__s1);
          stat(acStack_358,&sStack_158);
          *param_1 = *param_1 + 1;
          uVar7 = __extendsfdf2(*param_2);
          uVar8 = __floatsidf(sStack_158.st_blocks);
          uVar8 = __muldf3((int)((ulonglong)uVar8 >> 0x20),(int)uVar8,uVar1,uVar2);
          uVar8 = __muldf3((int)((ulonglong)uVar8 >> 0x20),(int)uVar8,DAT_0044af10,DAT_0044af14);
          uVar7 = __adddf3((int)((ulonglong)uVar7 >> 0x20),(int)uVar7,
                           (int)((ulonglong)uVar8 >> 0x20),(int)uVar8);
          uVar6 = __truncdfsf2((int)((ulonglong)uVar7 >> 0x20),(int)uVar7);
          *param_2 = uVar6;
        }
      }
    }
    else {
      fix_system("rm -rf /root/corefile");
    }
  }
  return;
}


