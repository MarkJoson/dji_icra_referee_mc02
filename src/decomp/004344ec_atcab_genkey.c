/* 004344ec atcab_genkey */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */
#define k_atca_genkey_mode_public 4 /* public-key generation mode passed to atcab_genkey_base */

void atcab_genkey(undefined2 key_id,undefined4 pubkey_out)

{
  atcab_genkey_base(k_atca_genkey_mode_public,key_id,0,pubkey_out);
  return;
}


