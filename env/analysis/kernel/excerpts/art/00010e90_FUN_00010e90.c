/* 00010e90 FUN_00010e90 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00010e90(int param_1,int *param_2)

{
  int iVar1;
  undefined4 uVar2;
  
  if (((*(uint *)(param_1 + 0x1c) & 0x4010) != 0) ||
     (_high_memory + 0x80000000U <= (uint)(param_2[0x13] << 0xc))) {
    param_2[9] = param_2[9] & 0xfffff8ffU | 0x200;
  }
  iVar1 = remap_pfn_range(param_2,*param_2,param_2[0x13],param_2[1] - *param_2,param_2[9]);
  uVar2 = 0xfffffff5;
  if (iVar1 == 0) {
    uVar2 = 0;
  }
  return uVar2;
}


