/* 0042bd34 FUN_0042bd34 */

void FUN_0042bd34(undefined4 param_1,int param_2)

{
  undefined4 uVar1;
  undefined4 uVar2;
  int iVar3;
  byte bVar4;
  char cVar5;
  unsigned char __pad16[16]; unsigned char __frame[535];
#define local_20 (*( undefined1 * )( __frame + 0 ))
#define local_1f (*( char * )( __frame + 1 ))
#define local_1e (*( undefined1 * )( __frame + 2 ))
#define local_1d (*( undefined4 * )( __frame + 3 ))
#define local_18 (*( undefined1 (*)[8] )( __frame + 8 ))

  bVar4 = *(byte *)(param_2 + 9) & 0x1f;
  if ((*(byte *)(param_2 + 9) & 0x1f) == 0) {
    cVar5 = '\x01';
  }
  else {
    cVar5 = (bVar4 == 1) + '\x02';
  }
  local_20 = *(undefined1 *)(param_2 + 0xf);
  uVar1 = HOST_ENDIAN_FLOAT(*(undefined4 *)(param_2 + 0x14));
  local_1e = __fixunssfsi(uVar1);
  local_1d = *(undefined4 *)(param_2 + 0x10);
  local_1f = cVar5;
  FUN_0042bc2c(0x207,&local_20,7);
  uVar1 = HOST_ENDIAN_FLOAT(*(undefined4 *)(param_2 + 0x10));
  uVar2 = Shooter_GetSpeedThreshold(bVar4);
  iVar3 = __gtsf2(uVar1,uVar2);
  if (0 < iVar3) {
    local_18[0] = 0x20;
    FUN_0042bc2c(0x206,local_18,1);
  }
  uVar1 = GameState_GetShootHeat(bVar4);
  uVar2 = GameState_GetShootHeatThreshold(bVar4);
  uVar2 = __addsf3(uVar2,uVar2);
  iVar3 = __gtsf2(uVar1,uVar2);
  if (0 < iVar3) {
    local_18[0] = 0x30;
    FUN_0042bc2c(0x206,local_18,1);
  }
  return;
}


