/* 004312ac update_random_ip_addr */

/* WARNING: Removing unreachable block (ram,0x00431348) */

void update_random_ip_addr(int param_1)

{
  uint uVar1;
  int iVar2;
  char cVar3;
  unsigned char __pad16[16]; unsigned char __frame[20];
#define local_18 (*( byte (*)[12] )( __frame + 0 ))
  uVar1 = sysparam_get_robotid();
  if ((uVar1 - 1 & 0xff) < 200) {
    if (0xb < uVar1) {
      cVar3 = '\0';
      if (uVar1 < 0x70) {
        cVar3 = ((char)uVar1 + -100) * '\x05' + 'F';
      }
      goto LAB_00431318;
    }
    cVar3 = (char)(uVar1 << 2);
  }
  else {
    uVar1 = 1;
    cVar3 = '\x04';
  }
  cVar3 = (char)uVar1 + cVar3 + '\x0f';
LAB_00431318:
  iVar2 = read_dev_urandom(local_18,1);
  if (iVar2 != 0) {
    iVar2 = rand();
    local_18[0] = (byte)iVar2;
  }
  *(byte *)(param_1 + 3) = cVar3 + local_18[0] % 5;
  return;
}


