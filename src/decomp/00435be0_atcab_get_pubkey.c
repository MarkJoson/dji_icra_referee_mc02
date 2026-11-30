/* 00435be0 atcab_get_pubkey */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

void atcab_get_pubkey(undefined2 key_id,undefined4 pubkey_out)

{
  atcab_genkey_base(0,key_id,0,pubkey_out);
  return;
}


