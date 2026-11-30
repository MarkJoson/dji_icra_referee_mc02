#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <pthread.h>
#include <termios.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <sys/select.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <dirent.h>
typedef unsigned char undefined1;
#define __UA __attribute__((aligned(1)))
typedef unsigned short __UA undefined2;
typedef unsigned int __UA undefined3, undefined4;
typedef int __UA int_u;
typedef short __UA short_u;
typedef unsigned int __UA uint_u;
typedef unsigned short __UA ushort_u;
typedef long __UA long_u;
typedef unsigned long __UA ulong_u;
typedef unsigned char __UA uchar_u;
typedef unsigned long long undefined5, undefined6, undefined7, undefined8;







typedef unsigned int undefined;
typedef unsigned char byte, uchar;
typedef unsigned short __UA ushort, word;
typedef unsigned int __UA uint, dword;
typedef unsigned long ulong;
typedef unsigned long long qword;
typedef signed char sbyte;
/* Ghidra semantics: `code *p` is a function address; `(*p)()` calls it
   with exactly one dereference, so `code` must be the function TYPE. */
typedef int code();
typedef void (*__start_routine)(void *);
typedef unsigned long long ulonglong;
typedef signed long long longlong;
typedef unsigned char bool;
enum { false = 0, true = 1 };
struct timeval;
typedef struct timeval timeval;
struct stat;
typedef struct stat stat_t;
struct sockaddr; typedef struct sockaddr sockaddr;
struct statfs { long f_bsize, f_frsize, f_blocks, f_bfree, f_bavail, f_files, f_ffree; };
typedef void EVP_PKEY_CTX;
typedef int int3; typedef unsigned int uint3;
struct timespec; typedef struct timespec timespec;
struct dirent; typedef struct dirent dirent;
struct termios; typedef struct termios termios;
#define CONCAT11(a,b) ((((unsigned int)(a))<<8)|((unsigned int)(b)&0xff))
#define CONCAT12(a,b) ((((unsigned int)(a))<<16)|((unsigned int)(b)&0xffff))
#define CONCAT13(a,b) ((((unsigned int)(a))<<24)|((unsigned int)(b)&0xffffff))
#define CONCAT21(a,b) ((((unsigned int)(a))<<8)|((unsigned int)(b)&0xff))
#define CONCAT22(a,b) ((((unsigned int)(a))<<16)|((unsigned int)(b)&0xffff))
#define CONCAT31(a,b) ((((unsigned int)(a))<<24)|((unsigned int)(b)&0xffffff))
#define CONCAT44(a,b) (((unsigned long long)(a))<<32|((unsigned int)(b)))
extern unsigned char __gold_rodata, __gold_data, __gold_bss;
typedef unsigned int ret_t;

void my_exit(int code);
#define exit my_exit
