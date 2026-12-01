#include <sys/mman.h>
__attribute__((constructor)) static void m(void){
  void *a = mmap((void*)0x100000000UL, 0x20000, PROT_READ|PROT_WRITE|PROT_EXEC,
                 MAP_FIXED|MAP_PRIVATE|MAP_ANONYMOUS, -1, 0);
  (void)a;
}
