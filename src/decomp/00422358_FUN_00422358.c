/* 00422358 FUN_00422358 */

/* WARNING: Removing unreachable block (ram,0x00422380) */

void FUN_00422358(void)

{
  undefined1 auStack_28 [24];
  unsigned char __pad16[16]; unsigned char __frame[16];
#define local_10 (*( undefined4 * )( __frame + 0 ))
  local_10 = CONCAT22(1,local_10._2_2_) & 0xffff00ff;
  if (DAT_0049166c % 10 == 0) {
    protocol_sendcfg_receiver(auStack_28,3,0,0);
    FUN_004222e4(auStack_28,local_10,1);
    protocol_sendcfg_receiver(auStack_28,3,1,1);
    FUN_004222e4(auStack_28,local_10,1);
    protocol_sendcfg_receiver(auStack_28,3,0,2);
    FUN_004222e4(auStack_28,local_10,1);
  }
  DAT_0049166c = DAT_0049166c + 1;
  if (DAT_0049166c == -1) {
    DAT_0049166c = 1;
  }
  return;
}


