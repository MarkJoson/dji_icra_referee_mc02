/* 0043697c atcab_sha_base */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

undefined4 atcab_sha_base(undefined1 opcode,ushort length,int data)

{
  undefined4 status;
  
  if ((length == 0) || ((data != 0 && (length < 0x41)))) {
    status = atcab_sha_send_cmd(opcode);
    return status;
  }
  return 0xe2;
}


