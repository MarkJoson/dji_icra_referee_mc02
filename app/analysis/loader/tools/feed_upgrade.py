#!/usr/bin/env python3
# Feed a synthetic inner container to rm_deamon under qemu via its UDP control port.
import socket, struct, hashlib, time, os, sys

DEV = b'\xff'*12
S = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)

CRC8_TAB=[0,94,188,226,97,63,221,131,194,156,126,32,163,253,31,65]
def crc8(data):
    t=bytearray(256)
    # regenerate table with poly reflected? use exact RMTool table from source
    import re
    global CRC8_TAB
    return _crc8(data,0x77)

def _crc8(data,crc):
    # table from RMTool
    TAB = bytes.fromhex(
      "005ebce2613fdd83c29c7e20a3fd1f419dc3217ffca2401e5f01e3bd3e6082dc"
      "2391e7df82bfaf1e1ce327215d719d91ea1e22741c79cbd83792e495a39e")
    # only first 64 shown; regenerate full table programmatically instead
    return _gen(data,crc)

def _gen(data,crc):
    tab=[]
    for i in range(256):
        c=i
        for _ in range(8):
            c = (c>>1)^0x8C if c&1 else c>>1
        tab.append(c&0xff)
    for b in data:
        crc = tab[crc ^ b]
    return crc

def crc16(data):
    tab=[]
    for i in range(256):
        w=i
        for _ in range(8):
            w=(w>>1)^0x8408 if w&1 else w>>1
        tab.append(w&0xffff)
    w=0x1862
    for b in data:
        w=(w>>8)^tab[(w^b)&0xff]
    return w

def frame(cmd, payload, seq=0):
    h=bytearray(14)
    h[0]=0x5a
    struct.pack_into('<H',h,1,len(payload))
    struct.pack_into('<H',h,3,seq)
    h[5]=0x01; h[6]=0x00          # robot type/id
    h[7]=0x01; h[8]=0x00          # receiver type/id -> module 1
    h[9]=0x81; h[10]=0x00         # sender type/id
    struct.pack_into('<H',h,11,cmd)
    h[13]=crc8(h[:13])
    body=bytes(h)+payload
    return body+struct.pack('<H',crc16(body))

def send(cmd,payload,sq=0):
    S.sendto(frame(cmd,payload,sq),('127.0.0.1',60000))

img=b'#!/bin/sh\necho ok > /tmp/upd_marker\necho F1\n'
inner=struct.pack('>III',0x899a1bcd,1,len(img)+32)+struct.pack('>5I',len(img),0,0,0,0)+img
size=len(inner)
md5=hashlib.md5(inner).digest()
hdr=bytearray(84)
struct.pack_into('<I',hdr,0,1)
struct.pack_into('<I',hdr,4,0x12000007)
struct.pack_into('<I',hdr,8,0)
struct.pack_into('<I',hdr,0xc,0x80000000)
struct.pack_into('<I',hdr,0x10,0)
struct.pack_into('<I',hdr,0x14,0)
struct.pack_into('<I',hdr,0x18,size)
struct.pack_into('<I',hdr,0x1c,0x01000100)
struct.pack_into('<I',hdr,0x20,0)
hdr[0x30:0x40]=md5
struct.pack_into('<H',hdr,0x50,crc16(hdr[:0x52]))
print("inner size",size,"md5",md5.hex())
send(0x86,bytes(hdr)+DEV)
time.sleep(0.3)
for k in range((size+255)//256):
    chunk=inner[k*256:(k+1)*256]
    chunk=chunk+b'\0'*(256-len(chunk))
    send(0x82,struct.pack('<I',k)+chunk+DEV, k & 0xffff)
    time.sleep(0.02)
time.sleep(0.3)
send(0x83,bytes([1])+md5+DEV)
time.sleep(1.5)
print("tmp_bin size", os.path.getsize('/tmp/tmp_bin') if os.path.exists('/tmp/tmp_bin') else 'missing')
print("marker", open('/tmp/upd_marker').read() if os.path.exists('/tmp/upd_marker') else 'missing')
