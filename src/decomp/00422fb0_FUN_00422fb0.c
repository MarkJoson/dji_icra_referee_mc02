/* 00422fb0 FUN_00422fb0 */

/* WARNING: Removing unreachable block (ram,0x00422fe8) */

void FUN_00422fb0(void)

{
  ushort uVar1;
  ushort uVar2;
  int iVar3;
  undefined1 auStack_28 [24];
  unsigned char __pad16[16]; unsigned char __frame[271];
#define local_10 (*( undefined4 * )( __frame + 0 ))
  protocol_sendcfg_receiver(auStack_28,2,7,0x1f);
  if (DAT_0049165c % 10 == 0) {
    FUN_004222e4(auStack_28,DAT_004913c4,0);
    iVar3 = sysparam_get_robotcolor();
    uVar1 = local_10._2_2_;
    local_10._2_2_ = local_10._2_2_ & 0xff;
    uVar2 = local_10._2_2_;
    local_10 = (uint)local_10._2_2_;
    if (DAT_004913a1 == '\0') {
      DAT_004913a1 = '\x01';
    }
    else {
      if (iVar3 == 2) {
        local_10._2_2_ = CONCAT11(0xff,(char)uVar1);
        local_10 = (uint)local_10._2_2_;
      }
      else {
        local_10 = CONCAT13(0xff,(uint3)uVar2);
      }
      DAT_004913a1 = '\0';
    }
    FUN_004229d0(auStack_28,local_10);
  }
  DAT_0049165c = DAT_0049165c + 1;
  if (DAT_0049165c == -1) {
    DAT_0049165c = 1;
  }
  return;
}


