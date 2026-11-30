/* 0043612c atcab_write_bytes_zone */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

int atcab_write_bytes_zone(byte zone,ushort slot,uint offset,int data,uint length)

{
  int status;
  uint data_idx;
  uint block;
  uint block_offset;
  unsigned char __pad16[16]; unsigned char __frame[16];
#define zone_size (*( uint (*)[2] )( __frame + 0 ))
  zone_size[0] = 0;
  if (zone < 3) {
    if ((((zone != 2) || (status = 0xe2, slot < 0x10)) && (status = 0, length != 0)) &&
       ((status = 0xe2, data != 0 && (status = 0xe2, ((length | offset) & 3) == 0)))) {
      status = atcab_get_zone_size(zone,slot,zone_size);
      if ((status == 0) && (status = 0xe2, length + offset <= zone_size[0])) {
        block = offset >> 5;
        block_offset = (offset & 0x1f) >> 2;
        data_idx = 0;
LAB_004361f8:
        status = 0;
        if (data_idx < length) {
          if ((block_offset == 0) && (0x1f < length - data_idx)) {
            if ((zone != 0) || (block != 2)) {
              status = atcab_write_zone(zone,slot,block & 0xff,0,data + data_idx,0x20);
              data_idx = data_idx + 0x20;
              if (status != 0) {
                return status;
              }
              block = block + 1;
              goto LAB_004361f8;
            }
LAB_0043628c:
            status = atcab_write_zone(zone,slot,block & 0xff,block_offset,data + data_idx,4);
            if (status != 0) {
              return status;
            }
          }
          else if ((zone != 0) || ((block != 2 || (block_offset != 5)))) goto LAB_0043628c;
          block_offset = block_offset + 1;
          data_idx = data_idx + 4;
          if (block_offset == 8) {
            block = block + 1;
            block_offset = 0;
          }
          goto LAB_004361f8;
        }
      }
    }
  }
  else {
    status = 0xe2;
  }
  return status;
}


