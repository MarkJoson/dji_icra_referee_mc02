/* 004431f8 param_read */

int param_read(undefined *param_1,int param_2,void *param_3)

{
  __off_t _Var1;
  ssize_t sVar2;
  size_t sVar3;
  size_t __n;
  int iVar4;
  size_t __nbytes;
  pthread_mutex_t *__mutex;
  undefined1 auStack_228 [512];
  unsigned char __pad16[16]; unsigned char __frame[732];
extern void dbgv(const char*,unsigned);
#define local_28 (*( __off_t * )( __frame + 0 ))
#define local_24 (*( int_u * )( __frame + 4 ))
#define local_20 (*( int_u * )( __frame + 8 ))

  { unsigned r; __asm__ volatile("lw %0,1492($30)":"=r"(r)); dbgv("pr_ent",r); }
  local_28 = 0;
  local_24 = 0;
  local_20 = 0;
  if (param_1 == (undefined *)0x0) {
    param_1 = &DAT_01897890;
  }
  __mutex = (pthread_mutex_t *)(param_1 + 0x44);
  if (*(int_u *)(param_1 + 0x40) < 0) {
    iVar4 = -1;
  }
  else {
    pthread_mutex_lock(__mutex); { unsigned r; __asm__ volatile("lw %0,1492($30)":"=r"(r)); dbgv("pr_lock",r); }
    do {
      _Var1 = lseek(*(int_u *)(param_1 + 0x40),local_28,0); { unsigned r; __asm__ volatile("lw %0,1492($30)":"=r"(r)); dbgv("pr_lseek",r); }
      if (_Var1 < 0) {
        pthread_mutex_unlock(__mutex); { unsigned r; __asm__ volatile("lw %0,1492($30)":"=r"(r)); dbgv("pr_unl1",r); }
        return -1;
      }
      sVar2 = read(*(int_u *)(param_1 + 0x40),&local_28,0xc); { unsigned r; __asm__ volatile("lw %0,1492($30)":"=r"(r)); dbgv("pr_read1",r); }
      if (sVar2 < 1) {
        iVar4 = -1;
        goto LAB_00443308;
      }
    } while (local_20 != param_2);
    if (param_3 != (void *)0x0) {
      __nbytes = local_24 - 0xc;
      do {
        sVar3 = read(*(int_u *)(param_1 + 0x40),auStack_228,__nbytes); { unsigned r; __asm__ volatile("lw %0,1492($30)":"=r"(r)); dbgv("pr_read2",r); }
        if ((int)sVar3 < 1) break;
        __n = sVar3;
        if ((int)__nbytes < (int)sVar3) {
          __n = __nbytes;
        }
        __nbytes = __nbytes - sVar3;
        memcpy(param_3,auStack_228,__n); { unsigned r; __asm__ volatile("lw %0,1492($30)":"=r"(r)); dbgv("pr_mcopy",r); }
        param_3 = (void *)((int)param_3 + sVar3);
      } while (0 < (int)__nbytes);
    }
    iVar4 = local_24 + -0xc;
LAB_00443308:
    pthread_mutex_unlock(__mutex);
  }
  return iVar4;
}


