/* 00436df0 atGetExecTime */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

undefined2 atGetExecTime(int cmd_index)

{
  return *(undefined2 *)(exectimes_204a + cmd_index * 2);
}


