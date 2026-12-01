/* Symbols that Ghidra did not emit as decompilation units.
 *
 * The five wrapper functions below are 8-byte tail-call thunks in the
 * original wifiapp ELF (verified against golden/wifiapp.elf):
 *   protocol_port_zalloc      -> heap_malloc
 *   protocol_port_free        -> heap_free
 *   get_coredump_enable       -> sysparam_get_coredump_enable
 *   atcab_nonce_rand          -> atcab_challenge_seed_update
 *   wifi_update_state_pre     -> wifi_get_link_info_pre
 * They are reproduced as direct calls so the rebuilt binary keeps the
 * original allocator, coredump, ATSHA nonce and Wi-Fi pre-update behaviour.
 */

extern int heap_malloc();
extern void heap_free();
extern unsigned char sysparam_get_coredump_enable();
extern int atcab_challenge_seed_update();
extern void wifi_get_link_info_pre();

unsigned int _local_6c, _local_68, _local_34;

extern unsigned int register0x00000074;
unsigned int register0x00000074;

void *protocol_port_zalloc(unsigned int n) { return (void *)heap_malloc(n); }
void protocol_port_free(void *p) { heap_free(p); }
unsigned char get_coredump_enable(void) { return sysparam_get_coredump_enable(); }
int atcab_nonce_rand(void *seed, void *seed_digest)
{
  return atcab_challenge_seed_update(seed, seed_digest);
}
void wifi_update_state_pre(void) { wifi_get_link_info_pre(); }

/* Ghidra's trap() marker for compiler-generated division checks. */
void trap() {}
