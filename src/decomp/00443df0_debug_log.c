/* 00443df0 debug_log */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int debug_log(uint param_1,char *param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  uint *puVar4;
  char *param3;
  undefined4 local_res8;
  undefined4 local_resc;
  char acStack_230 [512];
  unsigned char __pad16[16]; unsigned char __frame[65551];
#define local_30 (*( undefined4 * )( __frame + 0 ))
#define local_2c (*( undefined4 * )( __frame + 4 ))
#define local_28 (*( undefined4 * )( __frame + 8 ))
#define local_24 (*( undefined4 * )( __frame + 12 ))
#define local_20 (*( undefined4 * )( __frame + 16 ))
#define local_1c (*( undefined4 * )( __frame + 20 ))

  undefined4 *local_18;
  
  if (param_1 <= DAT_0048a5ac) {
    iVar2 = 0;
    do {
      iVar1 = iVar2 + 1;
      if (_DAT_0048a5a0 >> 0x18 == *(uint *)(&DAT_004748a0 + iVar2 * 8)) {
        param3 = (&PTR_s_Invalid_004748a4)[iVar2 * 2];
        goto LAB_00443e60;
      }
      iVar2 = iVar1;
    } while (iVar1 != 8);
    param3 = (char *)0x0;
LAB_00443e60:
    puVar4 = &DAT_004748e0;
    iVar2 = 0;
    do {
      if (((_DAT_0048a5a0 >> 8 & 0xff) == *puVar4) &&
         ((_DAT_0048a5a0 >> 5 & 7) == (uint)*(byte *)(puVar4 + 1))) {
        if (param3 == (char *)0x0) {
          return -1;
        }
        local_res8 = param_3;
        local_resc = param_4;
        iVar2 = snprintf(acStack_230,0x200,"%s;%d;%s;%d;%08x;%08x;%d;",param3,
                         _DAT_0048a5a0 >> 0x10 & 0xff,&UNK_004748e5 + iVar2 * 0xc,
                         _DAT_0048a5a0 & 0x1f,DAT_0048a5a4,DAT_0048a5a8,param_1);
        local_18 = &local_res8;
        uVar3 = vsnprintf(acStack_230 + iVar2,0x200 - iVar2,param_2,local_18);
        if (0 < iVar2) {
          local_30 = 0;
          local_2c = 0;
          local_28 = 0;
          local_24 = 0;
          local_20 = 0;
          local_1c = 0;
          protocol_sendcfg_receiver(&local_30,0x82,0,0);
          protocol_send_v0(&local_30,0x2c,acStack_230,iVar2 + (uVar3 & 0xffff));
        }
        return iVar2;
      }
      iVar2 = iVar2 + 1;
      puVar4 = puVar4 + 3;
    } while (iVar2 != 0xc);
  }
  return -1;
}


