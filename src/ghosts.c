int rm_quiet;
unsigned int _local_6c, _local_68, _local_34;

/* stderr hex trace: "<tag>=<value>" */
void dbgv(const char *tag, unsigned v)
{
  volatile char pad[1000];
  char b[64]; int n = 0; pad[999] = 0;
  const char *h = "0123456789abcdef";
  while (*tag) b[n++] = *tag++;
  b[n++] = '=';
  for (int sh = 28; sh >= 0; sh -= 4) b[n++] = h[(v >> sh) & 15];
  b[n++] = '\n';
  write(2, b, n);
}
void trap(void) {}
extern unsigned int register0x00000074;
void *protocol_port_zalloc(unsigned int n){return calloc(1,n);} void protocol_port_free(void *p){free(p);}
unsigned int register0x00000074;
int get_coredump_enable(void){return 1;} int atcab_nonce_rand(){return 0;}
int wifi_update_state_pre(void){return 0;}


void my_exit(int code)
{
  dbgv("EXIT", (unsigned)__builtin_return_address(0));
  _exit(code);
}
