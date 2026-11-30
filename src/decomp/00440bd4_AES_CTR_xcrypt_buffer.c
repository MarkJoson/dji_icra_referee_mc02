/* 00440bd4 AES_CTR_xcrypt_buffer */

void AES_CTR_xcrypt_buffer(int param_1,int param_2,int param_3,int param_4)

{
  byte bVar1;
  byte bVar2;
  byte bVar3;
  byte bVar4;
  byte bVar5;
  byte bVar6;
  int iVar7;
  byte *pbVar8;
  byte *pbVar9;
  int iVar10;
  int iVar11;
  byte *pbVar12;
  int iVar13;
  unsigned char __pad16[16]; unsigned char __frame[40];
#define local_48 (*( byte (*)[16] )( __frame + 0 ))
#define local_38 (*( undefined4 * )( __frame + 16 ))
#define local_30 (*( int_u * )( __frame + 24 ))

  byte *local_34;

  iVar7 = 0x10;
  iVar13 = 0;
  local_34 = (byte *)((int)&local_38 + 2);
  do {
    if (iVar13 == param_4) {
      return;
    }
    if (iVar7 == 0x10) {
      memcpy(local_48,(void *)(param_1 + 0xb0),0x10);
      FUN_00440b30(0,local_48,param_1);
      local_38 = local_48 + 4;
      iVar7 = 0x10;
      iVar10 = 1;
      do {
        pbVar8 = local_48;
        iVar11 = 0;
        do {
          do {
            pbVar12 = pbVar8 + iVar11;
            iVar11 = iVar11 + 4;
            *pbVar12 = (&DAT_004743ec)[*pbVar12];
            bVar6 = local_48[0xd];
            bVar5 = local_48[7];
            bVar4 = local_48[6];
            bVar3 = local_48[3];
            bVar2 = local_48[2];
            bVar1 = local_48[1];
          } while (iVar11 != iVar7);
          pbVar8 = pbVar8 + 1;
          iVar11 = 0;
        } while (pbVar8 != local_38);
        local_48[1] = local_48[5];
        local_48[5] = local_48[9];
        local_48[0xd] = bVar1;
        local_48[9] = bVar6;
        local_48[2] = local_48[10];
        local_48[10] = bVar2;
        local_48[6] = local_48[0xe];
        local_48[0xe] = bVar4;
        local_48[3] = local_48[0xf];
        local_48[0xf] = local_48[0xb];
        local_48[7] = bVar3;
        local_48[0xb] = bVar5;
        pbVar8 = local_48 + 2;
        do {
          pbVar12 = local_34;
          bVar1 = pbVar8[-2];
          bVar2 = bVar1 ^ pbVar8[-1];
          bVar3 = bVar2 ^ pbVar8[1] ^ *pbVar8;
          pbVar9 = pbVar8 + 4;
          pbVar8[-2] = bVar3 ^ bVar1 ^ ((char)bVar2 >> 7) * -0x1b ^ bVar2 << 1;
          bVar2 = pbVar8[-1] ^ *pbVar8;
          pbVar8[-1] = bVar3 ^ pbVar8[-1] ^ ((char)bVar2 >> 7) * -0x1b ^ bVar2 << 1;
          bVar2 = *pbVar8 ^ pbVar8[1];
          *pbVar8 = bVar3 ^ *pbVar8 ^ ((char)bVar2 >> 7) * -0x1b ^ bVar2 << 1;
          bVar1 = pbVar8[1] ^ bVar1;
          pbVar8[1] = bVar3 ^ pbVar8[1] ^ ((char)bVar1 >> 7) * -0x1b ^ bVar1 << 1;
          pbVar8 = pbVar9;
        } while (pbVar9 != pbVar12);
        iVar11 = iVar10 + 1;
        local_30 = iVar7;
        FUN_00440b30(iVar10,local_48,param_1);
        iVar7 = local_30;
        iVar10 = iVar11;
      } while (iVar11 != 10);
      pbVar8 = local_48;
      iVar7 = 0;
      do {
        do {
          pbVar12 = pbVar8 + iVar7;
          iVar7 = iVar7 + 4;
          *pbVar12 = (&DAT_004743ec)[*pbVar12];
          bVar6 = local_48[0xd];
          bVar5 = local_48[7];
          bVar4 = local_48[6];
          bVar3 = local_48[3];
          bVar2 = local_48[2];
          bVar1 = local_48[1];
        } while (iVar7 != 0x10);
        pbVar8 = pbVar8 + 1;
        iVar7 = 0;
      } while (pbVar8 != local_48 + 4);
      local_48[1] = local_48[5];
      local_48[5] = local_48[9];
      local_48[0xd] = bVar1;
      local_48[9] = bVar6;
      local_48[2] = local_48[10];
      local_48[10] = bVar2;
      local_48[6] = local_48[0xe];
      local_48[0xe] = bVar4;
      local_48[3] = local_48[0xf];
      local_48[0xf] = local_48[0xb];
      local_48[7] = bVar3;
      local_48[0xb] = bVar5;
      FUN_00440b30(10,local_48,param_1);
      iVar7 = 0xf;
      do {
        iVar10 = param_1 + iVar7;
        if (*(char *)(iVar10 + 0xb0) != -1) {
          *(char *)(iVar10 + 0xb0) = *(char *)(iVar10 + 0xb0) + '\x01';
          break;
        }
        iVar7 = iVar7 + -1;
        *(undefined1 *)(iVar10 + 0xb0) = 0;
      } while (iVar7 != -1);
      iVar7 = 0;
    }
    *(byte *)(param_2 + iVar13) = local_48[iVar7] ^ *(byte *)(param_3 + iVar13);
    iVar13 = iVar13 + 1;
    iVar7 = iVar7 + 1;
  } while( true );
}


