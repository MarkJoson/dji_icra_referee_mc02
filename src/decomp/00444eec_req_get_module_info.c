/* 00444eec req_get_module_info */

void req_get_module_info(undefined4 param_1,int param_2)

{
  uint uVar1;
  size_t sVar2;
  uint uVar3;
  uint uVar4;
  char *__s;
  size_t __n;
  int iVar5;
  undefined4 *puVar6;
  unsigned char __pad16[16]; unsigned char __frame[271];
#define local_a0 (*( undefined4 * )( __frame + 0 ))
#define local_9c (*( undefined2 * )( __frame + 4 ))
#define local_9a (*( undefined2 * )( __frame + 6 ))

  undefined1 auStack_98 [100];
  undefined1 auStack_34 [32];
  
  memset(&local_a0,0,0x6c);
  uVar4 = (uint)*(ushort *)(param_2 + 0xf);
  uVar1 = 0;
  if (uVar4 < (uint)DAT_01897992 + (uint)DAT_01897990) {
    do {
      uVar3 = uVar1 & 0xffff;
      if ((&DAT_0189799c)[uVar1 * 0x10] != '\0') {
        if (uVar4 == 0) {
          if ((&DAT_0189799c)[uVar1 * 0x10] != '\x01') {
            local_a0 = CONCAT13(1,local_a0._1_3_);
          }
          goto LAB_00444fb0;
        }
        uVar4 = uVar4 - 1 & 0xffff;
      }
      uVar1 = uVar1 + 1;
    } while (uVar1 != 0x1e);
    uVar3 = 0x1e;
  }
  else {
    local_a0 = CONCAT13(2,local_a0._1_3_);
    uVar3 = 0;
  }
LAB_00444fb0:
  if (local_a0._0_1_ == '\x02') {
    iVar5 = 1;
  }
  else {
    uVar1 = local_a0 & 0xff0000ff | uVar3 << 8;
    local_a0 = uVar1;
    if (local_a0._0_1_ == '\0') {
      puVar6 = (undefined4 *)(&DAT_01897994)[uVar3 * 4];
      sVar2 = strlen((char *)*puVar6);
      local_9c = (&DAT_01897998)[uVar3 * 8];
      local_9a = (&DAT_0189799a)[uVar3 * 8];
      local_a0 = CONCAT31(local_a0._0_3_,(char)sVar2);
      memcpy(auStack_98,(void *)*puVar6,sVar2 & 0xff);
      iVar5 = (sVar2 & 0xff) + 8;
    }
    else {
      local_9c = (&DAT_01897998)[uVar3 * 8];
      puVar6 = (undefined4 *)(&DAT_01897994)[uVar3 * 4];
      local_9a = (&DAT_0189799a)[uVar3 * 8];
      __s = (char *)*puVar6;
      if (__s != (char *)0x0) {
        sVar2 = strlen(__s);
        __n = 0xff;
        if ((sVar2 & 0xffff) < 0xff) {
          __n = sVar2 & 0xff;
        }
        local_a0 = CONCAT31(local_a0._0_3_,(char)__n);
        memcpy(auStack_98,(void *)*puVar6,__n);
      }
      iVar5 = (local_a0 & 0xff) + 8;
    }
  }
  protocol_sendcfg_receiver
            (auStack_34,*(undefined1 *)(param_2 + 8),*(byte *)(param_2 + 9) >> 5,
             *(byte *)(param_2 + 9) & 0x1f);
  protocol_send_v0(auStack_34,0xe8,&local_a0,iVar5);
  return;
}


