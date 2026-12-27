#!/usr/bin/env python3
# share.py DLL: mark all its sections shared, so that Windows 95 loads one copy for all programs above 2 GB
import struct,sys
p=sys.argv[1]; b=bytearray(open(p,'rb').read()); pe=struct.unpack_from('<I',b,0x3c)[0]; assert b[pe:pe+4]==b'PE\0\0'
n,opt=struct.unpack_from('<H',b,pe+6)[0],struct.unpack_from('<H',b,pe+20)[0]
assert struct.unpack_from('<I',b,pe+24+28)[0]>=0x80000000
for i in range(n):
    o=pe+24+opt+40*i+36; struct.pack_into('<I',b,o,struct.unpack_from('<I',b,o)[0]&~0x02000000|0x10000000)
open(p,'wb').write(b)
