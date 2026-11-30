/* 00425e30 FUN_00425e30 */

void FUN_00425e30(undefined4 param_1,int param_2)

{
  int iVar1;
  undefined1 auStack_30 [24];
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  
  local_18 = 0;
  local_14 = 0;
  local_10 = 0;
  local_c = 0;
  iVar1 = get_rootfs_version(&local_18,0x10);
  if (-1 < iVar1) {
    protocol_sendcfg_receiver
              (auStack_30,*(undefined1 *)(param_2 + 8),*(byte *)(param_2 + 9) >> 5,
               *(byte *)(param_2 + 9) & 0x1f);
    protocol_send_v0(auStack_30,0x140e,&local_18,0x10);
  }
  return;
}


