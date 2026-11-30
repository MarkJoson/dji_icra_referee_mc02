/* 0042fc3c IR_UpdateData */

void IR_UpdateData(void)

{
  int iVar1;
  unsigned char __pad16[16]; unsigned char __frame[20];
#define local_10 (*( char (*)[4] )( __frame + 0 ))
#define local_c (*( undefined4 * )( __frame + 4 ))

  iVar1 = lib_ir_read(local_10);
  if (0 < iVar1) {
    if (local_10[0] == '\x01') {
      DAT_004921f4 = local_c;
      return;
    }
    if (local_10[0] == '\x02') {
      return;
    }
  }
  DAT_004921f4 = 0;
  return;
}


