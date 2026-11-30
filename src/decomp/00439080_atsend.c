/* 00439080 atsend */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

void atsend(undefined1 *packet,char count)

{
  *packet = 3;
  ATSHA_ISendNBytes(packet,count + '\x01');
  return;
}


