/* 00434184 atcab_version */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

undefined4 atcab_version(char *version_str)

{
  strcpy(version_str,atca_version);
  return 0;
}


