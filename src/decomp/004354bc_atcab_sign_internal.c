/* 004354bc atcab_sign_internal */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */
#define k_atca_sign_mode_snapshot 0x40 /* sign mode bit requesting the serial-number snapshot */

void atcab_sign_internal(undefined2 key_id,byte mode,char is_snapshot,undefined4 signature)

{
  if (is_snapshot != '\0') {
    mode = mode | k_atca_sign_mode_snapshot;
  }
  atcab_sign_base(mode,key_id,signature);
  return;
}


