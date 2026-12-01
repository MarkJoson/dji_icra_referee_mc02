/* 80017b50 FUN_80017b50 */

void FUN_80017b50(void)

{
  undefined4 uVar1;
  undefined4 *puVar2;
  
  puVar2 = *(undefined4 **)PTR_DAT_8002ad74;
  uVar1 = FUN_80022320(puVar2 + 1,0xfffc);
  *puVar2 = uVar1;
  return;
}


