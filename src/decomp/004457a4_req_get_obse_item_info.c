/* 004457a4 req_get_obse_item_info */

void req_get_obse_item_info(undefined4 param_1,int param_2)

{
  uint uVar1;
  size_t sVar2;
  uint uVar3;
  int iVar4;
  char *__s;
  uint uVar5;
  int iVar6;
  unsigned char __pad16[16]; unsigned char __frame[242];
#define local_98 (*( char * )( __frame + 0 ))
#define local_97 (*( undefined1 * )( __frame + 1 ))
#define local_96 (*( undefined1 * )( __frame + 2 ))

  undefined1 auStack_95 [101];
  undefined1 auStack_30 [28];
  
  memset(&local_98,0,0x67);
  uVar1 = (uint)*(ushort *)(param_2 + 0x11);
  uVar3 = (uint)*(ushort *)(param_2 + 0xf);
  uVar5 = *(ushort *)(param_2 + 0x13) + uVar1 & 0xffff;
  if ((uVar3 < 0x1e) && ((&DAT_0189799c)[uVar3 * 0x10] == '\x01')) {
    iVar6 = (&DAT_01897994)[uVar3 * 4];
    iVar4 = *(int_u *)(iVar6 + 8);
    if ((uVar1 < *(ushort *)(iVar6 + 0x16)) &&
       (((int)(uint)*(byte *)(*(int_u *)(iVar6 + 0x10) + (uint)(*(ushort *)(param_2 + 0x11) >> 3)) >>
         (uVar1 & 7) & 1U) != 0)) {
      if ((*(ushort *)(iVar6 + 0x16) <= uVar5) ||
         ((*(ushort *)(param_2 + 0x13) != 0 &&
          (iVar6 = strcmp(*(char **)(iVar4 + uVar1 * 0x10 + 4),*(char **)(iVar4 + uVar5 * 0x10 + 4))
          , iVar6 != 0)))) {
        local_98 = '\x03';
      }
    }
    else {
      local_98 = '\x02';
    }
  }
  else {
    local_98 = '\x01';
    iVar4 = 0;
  }
  iVar6 = 1;
  if (local_98 == '\0') {
    iVar4 = iVar4 + uVar5 * 0x10;
    local_97 = *(undefined1 *)(iVar4 + 0xc);
    __s = *(char **)(iVar4 + 8);
    sVar2 = strlen(__s);
    local_96 = (undefined1)sVar2;
    iVar6 = (sVar2 & 0xff) + 3;
    memcpy(auStack_95,__s,sVar2 & 0xff);
  }
  protocol_sendcfg_receiver
            (auStack_30,*(undefined1 *)(param_2 + 8),*(byte *)(param_2 + 9) >> 5,
             *(byte *)(param_2 + 9) & 0x1f);
  protocol_send_v0(auStack_30,0xe2,&local_98,iVar6);
  return;
}


