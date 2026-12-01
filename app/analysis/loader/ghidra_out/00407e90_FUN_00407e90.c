/* 00407e90 FUN_00407e90 */

void FUN_00407e90(void)

{
  byte bVar1;
  byte *pbVar2;
  undefined *puVar3;
  undefined *puVar4;
  char *pcVar5;
  FILE *__stream;
  byte *pbVar6;
  
  puts(PTR_s_user_init_00407f70);
  pbVar6 = PTR_DAT_00407f74;
  *(undefined4 *)PTR_DAT_00407f74 = 0xffffffff;
  *(undefined4 *)(pbVar6 + 4) = 0xffffffff;
  *(undefined4 *)(pbVar6 + 8) = 0xffffffff;
  pbVar2 = DAT_00407f78;
  FUN_0040759c(pbVar6);
  do {
    bVar1 = *pbVar6;
    pbVar6 = pbVar6 + 1;
    printf(PTR_s__02x_00407f7c,(uint)bVar1);
  } while (pbVar6 != pbVar2);
  puts(PTR_s__00409174_0x1c_00407f80);
  puVar4 = PTR_s__etc_robomaster_config_loader_pa_00407f88;
  puVar3 = PTR_DAT_00407f84;
  *(undefined4 *)PTR_DAT_00407f84 = 0xffffffff;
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
  pbVar6 = PTR_DAT_00407f90;
  printf(PTR_s_loader_version__x_app_version__x_00407f8c,*(uint *)puVar3,*(uint *)(puVar3 + 4),
         (uint)(byte)puVar3[8],(uint)(byte)puVar3[9],(uint)(byte)puVar3[10],*(uint *)(puVar3 + 0xc),
         *(uint *)(puVar3 + 0x10),*(uint *)(puVar3 + 0x14));
  printf(PTR_s_app_md5__00407f94);
  do {
    printf(PTR_DAT_00407f98,(uint)*pbVar6);
    pbVar6 = pbVar6 + 1;
  } while (pbVar6 != PTR_DAT_00407f9c);
  __stream = *(FILE **)PTR___stdout_00407fa0;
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
  puts(PTR_s_loader_param_init_00407fa4);
  puVar4 = PTR_DAT_00407fa8;
  *(undefined **)(puVar3 + 0x14) = PTR_DAT_00407fa8;
  *(undefined4 *)puVar4 = 0xffffffff;
  *(undefined4 *)(puVar4 + 4) = 0xffffffff;
  *(undefined4 *)(puVar4 + 8) = 0xffffffff;
  FUN_00407680(PTR_s__etc_robomaster_config_app_param_00407fac,puVar4,3,0);
  return;
}


