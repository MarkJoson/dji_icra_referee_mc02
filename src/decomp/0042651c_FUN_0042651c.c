/* 0042651c FUN_0042651c */

void FUN_0042651c(undefined4 param_1,int param_2)

{
  uint uVar1;
  undefined1 auStack_40 [24];
  unsigned char __pad16[16]; unsigned char __frame[65300];
#define local_28 (*( uint * )( __frame + 0 ))
#define local_24 (*( uint * )( __frame + 4 ))
#define local_20 (*( undefined4 * )( __frame + 8 ))
#define local_1c (*( undefined4 * )( __frame + 12 ))
#define local_18 (*( undefined4 * )( __frame + 16 ))
#define local_14 (*( undefined4 * )( __frame + 20 ))

  if ((*(byte *)(param_2 + 8) ^ 0x80) < 2) {
    local_28 = 0;
    local_24 = 0;
    local_20 = 0;
    local_1c = 0;
    local_18 = 0;
    local_14 = 0;
    uVar1 = sysparam_get_appver();
    local_24 = uVar1 << 0x18 | uVar1 >> 0x18 | (uVar1 & 0xff0000) >> 8 | (uVar1 & 0xff00) << 8;
    uVar1 = sysparam_get_loaderver();
    local_28 = uVar1 << 0x18 | uVar1 >> 0x18 | (uVar1 & 0xff0000) >> 8 | (uVar1 & 0xff00) << 8;
    local_20 = 0xffffffff;
    local_1c = 0xffffffff;
    local_18 = 0xffffffff;
    wifi_get_mac(&local_20);
    protocol_sendcfg_receiver
              (auStack_40,*(undefined1 *)(param_2 + 8),*(byte *)(param_2 + 9) >> 5,
               *(byte *)(param_2 + 9) & 0x1f);
    protocol_send_v0(auStack_40,0x80,&local_28,0x18);
  }
  return;
}


