/* 00407a4c FUN_00407a4c */

undefined4 FUN_00407a4c(void)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = FUN_00407aa0(PTR_s__tmp_tmp_bin_00407a90);
  if (iVar1 == 0) {
    iVar1 = chmod(PTR_s__tmp_file1_bin_00407a94,0x1ff);
    if (iVar1 == -1) {
      puts(PTR_s_chmod__tmp_file1_bin_failed__00407a9c);
      uVar2 = 0xffffffff;
    }
    else {
      system(PTR_s__tmp_file1_bin_00407a94);
      uVar2 = 0;
    }
  }
  else {
    puts(PTR_s_filediv_failed__00407a98);
    uVar2 = 0xffffffff;
  }
  return uVar2;
}


