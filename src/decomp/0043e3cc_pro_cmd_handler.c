/* 0043e3cc pro_cmd_handler */
/* Renamed: param_1 -> pack */

void pro_cmd_handler(int pack)

{
  code *UNRECOVERED_JUMPTABLE;
  
  UNRECOVERED_JUMPTABLE = (code *)pro_cmd_get_handler(*(undefined2 *)(pack + 0xd));
  if (UNRECOVERED_JUMPTABLE == (code *)0x0) {
    return;
  }
                    /* WARNING: Could not recover jumptable at 0x0043e404. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)(pack);
  return;
}


