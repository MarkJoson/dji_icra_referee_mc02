import re,subprocess,sys,os,pathlib
ROOT = os.environ.get('MC02_ROOT') or str(pathlib.Path(__file__).resolve().parents[2])
import glob
SDK = os.environ.get('MC02_SDK') or (ROOT + '/tools/toolchain/sdk')
TC = glob.glob(SDK + '/staging_dir/toolchain-*')[0]
NM=TC+'/bin/mips-openwrt-linux-uclibc-nm'; OD=TC+'/bin/mips-openwrt-linux-uclibc-objdump'
def sym_addr(n):
    out=subprocess.check_output([NM,ROOT+'/build/app/wifiapp_rel.elf'],text=True,errors='ignore')
    for l in out.splitlines():
        p=l.split()
        if len(p)==3 and p[2]==n: return int(p[0],16) if p[1] in ('T','t') else None
    return None
def frame(n):
    a=sym_addr(n)
    if a is None: return None
    out=subprocess.check_output([OD,'-d','--start-address=0x%x'%a,'--stop-address=0x%x'%(a+12),ROOT+'/build/app/wifiapp_rel.elf'],text=True,errors='ignore')
    m=re.search(r'addiu\s+sp,sp,-(\d+)',out)
    return int(m.group(1)) if m else 0
pairs=[('src/decomp/00433f0c_gpio_read.c','gpio_read','s8'),
       ('src/decomp/00431c40_FUN_00431c40.c','FUN_00431c40','s8'),
       ('src/decomp/0041b6c8_UI_Init.c','UI_Init','s8'),
       ('src/decomp/00412330_sysparam_init.c','sysparam_init','s8'),
       ('src/decomp/00440f50_sleepus.c','sleepus','s8'),
       ('src/decomp/004411c8_get_timediff_us.c','get_timediff_us','s8'),
       ('src/decomp/00442e2c_param_init.c','param_init','s8'),
       ('src/decomp/0043da40_heap_malloc.c','heap_malloc','s8'),
       ('src/decomp/004428a0_module_state_errno_init.c','module_state_errno_init','s8'),
       ('src/decomp/00411ee0_main.c','main','s8'),
       ('src/decomp/004159fc_UiPageRegister.c','UiPageRegister','spv'),
       ('src/decomp/00431e80_key_read.c','key_read','s8'),
       ('src/decomp/004181b8_FUN_004181b8.c','FUN_004181b8','s8'),
       ('src/decomp/004164d8_FUN_004164d8.c','FUN_004164d8','s8'),
       ('src/decomp/00439b6c_wifi_connect_ssid.c','wifi_connect_ssid','s8'),
       ('src/decomp/00441fc0_fix_system.c','fix_system','s8')]
for f,n,mode in pairs:
    fr=frame(n)
    if fr is None: print('missing',n); continue
    off=fr-4
    p=ROOT+'/app/'+f; s=open(p).read()
    if mode=='s8':
        s2=re.sub(r'\b\d+\(\$30\)', '%d($30)'%off, s)
        if 'sa + ' in s: s2=re.sub(r'sa \+ \d+', 'sa + %d'%off, s2)
    else:
        s2=re.sub(r'spv \+ \d+', 'spv + %d'%off, s)
    if s2!=s: open(p,'w').write(s2)
# param_read reads sysparam slot at its s8: off = frame(param_read)+frame(sysparam)-4
f1=frame('param_read'); f2=frame('sysparam_init')
if f1 is not None and f2 is not None:
    off=f1+f2-4; p=ROOT+'/app/src/decomp/004431f8_param_read.c'; s=open(p).read()
    s2=re.sub(r'\b\d+\(\$30\)', '%d($30)'%off, s)
    if s2!=s: open(p,'w').write(s2)
print('done')
