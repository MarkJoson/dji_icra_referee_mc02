extern void dbgv(const char*,unsigned); extern int rm_quiet;
#include <stdlib.h>
/* 00441ae8 event_publish */

undefined4 event_publish(int_u *param_1,void *param_2,size_t param_3)

{
  undefined4 uVar1;
  undefined4 *puVar2;
  int iVar3;
  int_u *piVar4;
  int_u *piVar5;
  int_u *piVar6;
  int iVar7;
  pthread_mutex_t *ppVar8;
  unsigned char __pad16[16]; unsigned char __frame[28];
#define local_30 (*( timeval * )( __frame + 0 ))
  if (1) return 0;
  local_30.tv_sec = 0;
  local_30.tv_usec = 0;
  gettimeofday(&local_30,(__timezone_ptr_t)0x0);
  uVar1 = 0xfffffffe;
  if (param_1 != (int_u *)0x0) {
    if (*(int_u *)(*param_1 + 8) < (int)param_3) {
      uVar1 = 0xfffffffb;
    }
    else {
      if (param_2 != (void *)0x0) {
        piVar6 = *(int_u **)(*param_1 + 0x18);
        uVar1 = 0;
        if (piVar6 != (int_u *)0x0) {
          do {
            piVar5 = (int_u *)piVar6[1];
            if (piVar5[2] == 0) {
              ppVar8 = *(pthread_mutex_t **)(*param_1 + 0x24);
              pthread_mutex_lock(ppVar8);
              puVar2 = (undefined4 *)MemGetBlk(*param_1 + 0x1c);
              if (puVar2 == (undefined4 *)0x0) {
                iVar3 = *param_1;
                iVar7 = *(int_u *)(iVar3 + 0xc) - *(int_u *)(iVar3 + 0x10);
                if (*(int_u *)(iVar3 + 0x10) < *(int_u *)(iVar3 + 0xc)) {
                  if (2 < iVar7) {
                    iVar7 = 2;
                  }
                  iVar3 = heap_malloc((*(int_u *)(iVar3 + 8) + 0x17U & 0xfffffffc) * iVar7);
                  if (iVar3 != 0) {
                    MemAddBlksToPool(*param_1 + 0x1c,iVar3,iVar7);
                    *(int_u *)(*param_1 + 0x10) = *(int_u *)(*param_1 + 0x10) + iVar7;
                    puVar2 = (undefined4 *)MemGetBlk(*param_1 + 0x1c);
                  }
                }
              }
              pthread_mutex_unlock(ppVar8);
              if (puVar2 == (undefined4 *)0x0) {
                uVar1 = 0xffffffff;
              }
              else {
                memcpy(puVar2 + 5,param_2,param_3);
                iVar3 = *param_1;
                *puVar2 = 0;
                puVar2[1] = iVar3;
                puVar2[4] = param_3;
                puVar2[2] = local_30.tv_sec;
                puVar2[3] = local_30.tv_usec;
                ppVar8 = (pthread_mutex_t *)piVar5[4];
                pthread_mutex_lock(ppVar8);
                if ((uint)*piVar5 >= 0x10000000u || ((uint)*piVar5 < 0x10000u)) {
                  if (!rm_quiet) dbgv("pub_badhead",(unsigned)*piVar5); if (!rm_quiet) dbgv("pub_hsub",(unsigned)piVar5);
                }
                if (*piVar5 == 0) {
                  *piVar5 = (int)puVar2;
                }
                else {
                  if ((uint)piVar5[1] >= 0x10000000u || ((uint)piVar5[1] < 0x10000u)) {
                    if (!rm_quiet) dbgv("pub_badtail",(unsigned)piVar5[1]); if (!rm_quiet) dbgv("pub_tsub",(unsigned)piVar5);
                  }
                  *(undefined4 **)piVar5[1] = puVar2;
                }
                piVar5[1] = (int)puVar2;
LAB_00441d44:
                pthread_mutex_unlock(ppVar8);
              }
            }
            else {
              for (piVar4 = (int_u *)piVar5[3]; piVar4 != (int_u *)0x0; piVar4 = (int_u *)*piVar4) {
                if (piVar4[1] == *(int_u *)(*param_1 + 4)) {
                  iVar3 = piVar4[2];
                  if (iVar3 == 0) {
                    uVar1 = 0xfffffffc;
                    goto LAB_00441d58;
                  }
                  ppVar8 = (pthread_mutex_t *)piVar5[4];
                  pthread_mutex_lock(ppVar8);
                  memcpy((void *)(iVar3 + 0x14),param_2,param_3);
                  *(int_u *)(iVar3 + 4) = *param_1;
                  *(__time_t *)(iVar3 + 8) = local_30.tv_sec;
                  *(__suseconds_t *)(iVar3 + 0xc) = local_30.tv_usec;
                  goto LAB_00441d44;
                }
              }
              uVar1 = 0xfffffffc;
            }
LAB_00441d58:
            piVar6 = (int_u *)*piVar6;
            if (piVar6 == (int_u *)0x0) {
              return uVar1;
            }
          } while( true );
        }
      }
      uVar1 = 0xfffffffe;
    }
  }
  return uVar1;
}


