"""Exercise the linked x64 image with mock EFI services. Requires unicorn, pefile."""
import pefile, struct
from unicorn import Uc, UC_ARCH_X86, UC_MODE_64, UC_HOOK_CODE
from unicorn.x86_const import (UC_X86_REG_RCX, UC_X86_REG_RDX, UC_X86_REG_R8,
    UC_X86_REG_R9, UC_X86_REG_RSP, UC_X86_REG_RAX)
from pathlib import Path

# CLANGPDB uses 32-byte file alignment. Read the declared raw offsets
# directly because pefile rounds some of these offsets down to 512 bytes.
raw = Path('../EFI/BOOT/BOOTX64.EFI').read_bytes()
p = pefile.PE(data=raw, fast_load=True)
hdr = p.OPTIONAL_HEADER
assert p.FILE_HEADER.Machine == 0x8664 and hdr.Subsystem == 10
assert hdr.DATA_DIRECTORY[1].Size == 0  # no imports
base = 0x200000
image = bytearray(hdr.SizeOfImage)
image[:hdr.SizeOfHeaders] = raw[:hdr.SizeOfHeaders]
for section in p.sections:
    start, size = section.PointerToRawData, section.SizeOfRawData
    rva = section.VirtualAddress
    assert start + size <= len(raw) and rva + size <= len(image)
    image[rva:rva+size] = raw[start:start+size]

# Apply the image's x64 base relocations as a firmware loader would.
relocs = hdr.DATA_DIRECTORY[5]
pos = relocs.VirtualAddress
end = pos + relocs.Size
count = 0
while pos < end:
    page, length = struct.unpack_from('<II', image, pos)
    assert 8 <= length <= end - pos and length % 2 == 0
    for off in range(pos+8, pos+length, 2):
        entry, = struct.unpack_from('<H', image, off)
        if entry >> 12 == 0:
            continue
        assert entry >> 12 == 10  # IMAGE_REL_BASED_DIR64
        target = page + (entry & 0xfff)
        value, = struct.unpack_from('<Q', image, target)
        struct.pack_into('<Q', image, target, value + base - hdr.ImageBase)
        count += 1
    pos += length
assert count
u = Uc(UC_ARCH_X86, UC_MODE_64)
u.mem_map(0x10000, 0x800000)
u.mem_write(base,bytes(image))
def put(addr, value):
    u.mem_write(addr,struct.pack('<Q',value))
st,bs,gop,mode,info,cin,out = range(0x10000,0x17000,0x1000)
for addr,val in [(st+96,bs),(st+48,cin),(st+64,out),(out+72,0x17000),
                 (gop+24,mode),(mode+8,info),(info+4,800+(600<<32))]:
    put(addr,val)
calls = [bs+320,bs+80,bs+88,bs+96,bs+112,gop+16,cin+8,out+64,out+48,bs+64,bs+72]
for i,addr in enumerate(calls):
    put(addr,0x18000+i)
u.mem_write(0x18000,b'\xc3'*len(calls))
frames=[]
closed=[]
allocated=[]
freed=[]
keys=[None,13,None,100,None,32,None,120,None,112,None,112,None,27]
def service(u,addr,size,data):
    i=addr-0x18000
    a,b,c,d,sp=[u.reg_read(r) for r in (UC_X86_REG_RCX,UC_X86_REG_RDX,
        UC_X86_REG_R8,UC_X86_REG_R9,UC_X86_REG_RSP)]
    status=0
    if i==0: put(c,gop)
    if i==1: put(int.from_bytes(u.mem_read(sp+40,8),'little'),123)
    if i==4: closed.append(a)
    if i==5 and c==2:
        frames.append(bytes(u.mem_read(b,640*480*4)))
    if i==9:
        assert a==4 and b==640*480*4
        allocated.append(0x400000)
        put(c,allocated[-1])
    if i==10:
        freed.append(a)
    if i==6:
        k=keys.pop(0)
        if k is None: status=2**63+6
        else: u.mem_write(b,struct.pack('<HH',0,k))
    u.reg_write(UC_X86_REG_RAX,status)
u.hook_add(UC_HOOK_CODE,service,begin=0x18000,end=0x18010)
u.reg_write(UC_X86_REG_RCX,0x1a000)
u.reg_write(UC_X86_REG_RDX,st)
u.reg_write(UC_X86_REG_RSP,0x7fff08)
put(0x7fff08,0x19000)
u.emu_start(base+p.OPTIONAL_HEADER.AddressOfEntryPoint,0x19000,timeout=10000000)
assert allocated==freed==[0x400000]
assert closed==[123] and len(frames)==7 and len(set(frames))>=6 and not keys
assert u.reg_read(UC_X86_REG_RAX)==0
print('PASS: relocated EFI, keyboard, seven frames, timer closed, frame freed, EFI_SUCCESS')
