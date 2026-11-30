/* 00433840 scroll_text_change */

/* WARNING: Removing unreachable block (ram,0x004338b4) */

void scroll_text_change(char *param_1,char *param_2,undefined4 param_3,undefined4 param_4)

{
  size_t sVar1;
  size_t sVar2;
  undefined4 local_res8;
  undefined4 local_resc;
  char acStack_a0 [128];
  unsigned char __pad16[16]; unsigned char __frame[1016];
#define local_20 (*( timeval * )( __frame + 0 ))
  undefined4 *local_18;
  
  local_18 = &local_res8;
  local_res8 = param_3;
  local_resc = param_4;
  vsnprintf(acStack_a0,0x80,param_2,local_18);
  strcpy(param_1,acStack_a0);
  sVar1 = strlen(acStack_a0);
  sVar2 = strlen(param_1);
  if (sVar1 != sVar2) {
    gettimeofday(&local_20,(__timezone_ptr_t)0x0);
    param_1[0x88] = '\0';
    param_1[0x89] = '\0';
    param_1[0x8a] = '\0';
    param_1[0x8b] = '\0';
    *(int_u *)(param_1 + 0x90) = local_20.tv_usec / 1000 + local_20.tv_sec * 1000;
  }
  return;
}


