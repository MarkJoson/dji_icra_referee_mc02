/* 004362e4 atcab_read_bytes_zone */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

int atcab_read_bytes_zone(byte zone,ushort slot,uint offset,int data,uint length)

{
  int read_size;
  int status;
  int offset_in_block;
  uint data_idx;
  uint block;
  uint block_offset;
  undefined1 block_buf [32];
  unsigned char __pad16[16]; unsigned char __frame[24];
#define zone_size (*( uint (*)[2] )( __frame + 0 ))
#define copy_len (*( size_t * )( __frame + 8 ))

  zone_size[0] = 0;
  if (zone < 3) {
    if ((zone == 2) && (0xf < slot)) {
      return 0xe2;
    }
    if (length == 0) {
      return 0;
    }
    if (data != 0) {
      read_size = atcab_get_zone_size(zone,slot,zone_size);
      if (read_size != 0) {
        return read_size;
      }
      if (zone_size[0] < length + offset) {
        return 0xe2;
      }
      block = offset >> 5;
      read_size = 0x20;
      block_offset = 0;
      data_idx = 0;
      while( true ) {
        if (length <= data_idx) {
          return 0;
        }
        if ((read_size == 0x20) && (zone_size[0] + block * -0x20 < 0x20)) {
          block_offset = data_idx + offset >> 2 & 7;
          read_size = 4;
        }
        status = atcab_read_zone(zone,slot,block & 0xff,block_offset & 0xff,block_buf,read_size);
        if (status != 0) break;
        status = block_offset + block * 8;
        offset_in_block = 0;
        if ((uint)(status * 4) < offset) {
          offset_in_block = offset + status * -4;
        }
        copy_len = read_size - offset_in_block;
        if (length - data_idx < (uint)(read_size - offset_in_block)) {
          copy_len = length - data_idx;
        }
        memcpy((void *)(data + data_idx),block_buf + offset_in_block,copy_len);
        data_idx = data_idx + copy_len;
        if (read_size == 0x20) {
          block = block + 1;
        }
        else {
          block_offset = block_offset + 1;
        }
      }
      return status;
    }
  }
  return 0xe2;
}


