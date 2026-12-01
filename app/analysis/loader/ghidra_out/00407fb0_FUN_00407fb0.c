/* 00407fb0 FUN_00407fb0 */

void FUN_00407fb0(void *param_1,undefined4 param_2,size_t param_3)

{
  byte bVar1;
  byte *pbVar2;
  undefined *puVar3;
  undefined *puVar4;
  char cVar6;
  char *pcVar5;
  FILE *__stream;
  byte *pbVar7;
  
  if (*PTR_DAT_004080d0 != '\x01') {
    return;
  }
  FUN_00407718(param_1,param_3);
  cVar6 = FUN_00407a4c();
  *PTR_DAT_004080d4 = cVar6;
  if (cVar6 == -1) {
    memset(param_1,0,param_3);
  }
  else {
    puts(PTR_s_user_init_004080d8);
    pbVar7 = PTR_DAT_004080dc;
    *(undefined4 *)PTR_DAT_004080dc = 0xffffffff;
    *(undefined4 *)(pbVar7 + 4) = 0xffffffff;
    *(undefined4 *)(pbVar7 + 8) = 0xffffffff;
    pbVar2 = DAT_004080e0;
    FUN_0040759c(pbVar7);
    do {
      bVar1 = *pbVar7;
      pbVar7 = pbVar7 + 1;
      printf(PTR_s__02x_004080e4,(uint)bVar1);
    } while (pbVar7 != pbVar2);
    puts(PTR_s__00409174_0x1c_004080e8);
    puVar4 = PTR_s__etc_robomaster_config_loader_pa_004080f0;
    puVar3 = PTR_DAT_004080ec;
    *(undefined4 *)PTR_DAT_004080ec = 0xffffffff;
    *(undefined4 *)(puVar3 + 4) = 0xffffffff;
    *(undefined4 *)(puVar3 + 8) = 0xffffffff;
    *(undefined4 *)(puVar3 + 0xc) = 0xffffffff;
    *(undefined4 *)(puVar3 + 0x10) = 0xffffffff;
    *(undefined4 *)(puVar3 + 0x14) = 0xffffffff;
    *(undefined4 *)(puVar3 + 0x18) = 0xffffffff;
    *(undefined4 *)(puVar3 + 0x1c) = 0xffffffff;
    *(undefined4 *)(puVar3 + 0x20) = 0xffffffff;
    *(undefined4 *)(puVar3 + 0x24) = 0xffffffff;
    FUN_00407680(puVar4,puVar3,10,0);
    pbVar7 = PTR_DAT_004080f8;
    printf(PTR_s_loader_version__x_app_version__x_004080f4,*(uint *)puVar3,*(uint *)(puVar3 + 4),
           (uint)(byte)puVar3[8],(uint)(byte)puVar3[9],(uint)(byte)puVar3[10],
           *(uint *)(puVar3 + 0xc),*(uint *)(puVar3 + 0x10),*(uint *)(puVar3 + 0x14));
    printf(PTR_s_app_md5__004080fc);
    do {
      printf(PTR_DAT_00408100,(uint)*pbVar7);
      pbVar7 = pbVar7 + 1;
    } while (pbVar7 != PTR_DAT_00408104);
    __stream = *(FILE **)PTR___stdout_00408108;
    if (__stream->_lock == (_IO_lock_t *)0x0) {
      fputc(10,__stream);
    }
    else {
      pcVar5 = __stream->_IO_write_base;
      if (pcVar5 < __stream->_IO_buf_base) {
        __stream->_IO_write_base = pcVar5 + 1;
        *pcVar5 = '\n';
      }
      else {
        __fputc_unlocked(10);
      }
    }
    puts(PTR_s_loader_param_init_0040810c);
    puVar4 = PTR_DAT_00408110;
    *(undefined **)(puVar3 + 0x14) = PTR_DAT_00408110;
    *(undefined4 *)puVar4 = 0xffffffff;
    *(undefined4 *)(puVar4 + 4) = 0xffffffff;
    *(undefined4 *)(puVar4 + 8) = 0xffffffff;
    FUN_00407680(PTR_s__etc_robomaster_config_app_param_00408114,puVar4,3,0);
    FUN_0040646c();
    FUN_004085c0(1);
  }
  return;
}


