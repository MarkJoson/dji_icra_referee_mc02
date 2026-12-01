#!/usr/bin/env python3
import os,sys,time,socket,subprocess,signal,glob,hashlib,pathlib
HERE=pathlib.Path(__file__).resolve().parent
sys.path.insert(0,str(HERE))
import feed_upgrade as f
TMP='/tmp/rmrun2'; CTL='/tmp/rmctl2'
for d in (TMP,CTL): os.makedirs(d,exist_ok=True)
for n in ('tmp_bin','upd_marker','file1.bin'):
    try: os.unlink(TMP+'/'+n)
    except FileNotFoundError: pass
env=dict(os.environ,R='/tmp/rmtest_rootfs',CTL=CTL,TMPD=TMP,LOG='/tmp/rmctl2/devd.log')
p=subprocess.Popen([str(HERE/'run_upgrade_harness.sh')],env=env,start_new_session=True,stdout=open('/tmp/harness.out','wb'),stderr=subprocess.STDOUT)
sock=None
for i in range(100):
    if os.path.exists(TMP+'/rm_deamon.client'):
        try:
            sock=socket.socket(socket.AF_UNIX,socket.SOCK_DGRAM); sock.connect(TMP+'/rm_deamon.server'); break
        except OSError: sock=None
    time.sleep(0.1)
if sock is None: print('no ipc socket'); p.terminate(); sys.exit(1)
def send(cmd,pl,sq=0):
    fr=bytearray(f.frame(cmd,pl,sq)); fr[8]=1; sock.send(bytes(fr))
pid=None
for d in glob.glob('/proc/[0-9]*'):
    try: c=open(d+'/cmdline','rb').read()
    except: continue
    if b'rm_deamon' in c and b'mips-binfmt' in c: pid=int(d.split('/')[-1]); break
print('guest pid',pid,'ipc ok')
def rd(a,n):
    try:
        with open(f'/proc/{pid}/mem','rb',0) as m: m.seek(a); return m.read(n)
    except Exception: return b''
time.sleep(1.0)
send(0x86,bytes(f.hdr)+f.DEV)
time.sleep(0.3)
print('state after start',rd(0x41b4d4,8).hex())
send(0x82,(0).to_bytes(4,'little')+f.inner[:256].ljust(256,b'\0')+f.DEV,0)
time.sleep(0.5)
print('state after data',rd(0x41b4d4,8).hex())
print('tmp exists',os.path.exists(TMP+'/tmp_bin'), os.path.getsize(TMP+'/tmp_bin') if os.path.exists(TMP+'/tmp_bin') else '')
if os.path.exists(TMP+'/tmp_bin'):
    d=open(TMP+'/tmp_bin','rb').read()
    print('tmp md5',hashlib.md5(d[:76]).hexdigest(),'expected',hashlib.md5(f.inner).hexdigest())
    print('tmp head',d[:32].hex())
send(0x83,bytes([1])+hashlib.md5(f.inner).digest()+f.DEV)
time.sleep(1.5)
print('marker', open(TMP+'/upd_marker').read().strip() if os.path.exists(TMP+'/upd_marker') else 'missing')
print('file1', os.path.getsize(TMP+'/file1.bin') if os.path.exists(TMP+'/file1.bin') else 'missing')
print('state end',rd(0x41b4d4,16).hex())
os.killpg(os.getpgid(p.pid),signal.SIGKILL)
