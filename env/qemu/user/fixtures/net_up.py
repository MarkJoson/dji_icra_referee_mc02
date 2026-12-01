#!/usr/bin/env python3
"""Poke wifiapp WIFI_GetCurConnSsidType() (guest VA 0x48a054) to 1."""
import argparse, os, struct, sys, time
ap=argparse.ArgumentParser(); ap.add_argument("--pid",type=int,required=True); ap.add_argument("--seconds",type=float,default=30)
a=ap.parse_args(); end=time.time()+a.seconds; n=0
try:
    f=open(f"/proc/{a.pid}/mem","r+b",0)
except OSError as e:
    print("net_up: open mem:",e); sys.exit(1)
while time.time()<end:
    try:
        f.seek(0x48a054); f.write(struct.pack(">I",1)); f.flush(); n+=1
    except OSError: pass
    time.sleep(0.1)
print("net_up pokes",n)
