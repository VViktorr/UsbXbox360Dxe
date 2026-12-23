"""Reject unexpected EFI layouts before uploading an X64 boot driver."""
from pathlib import Path
from struct import unpack_from
import sys

data = Path(sys.argv[1]).read_bytes()


def require(condition, message):
    if not condition:
        raise SystemExit(message)


pe = unpack_from('<I', data, 60)[0]
sig, arch, count = unpack_from('<4sHH', data, pe)
opt = pe + 24
table = opt + unpack_from('<H', data, pe + 20)[0]
require(sig == b'PE\0\0' and arch == 0x8664 and count, 'Expected AMD64 PE')
require(unpack_from('<H', data, opt)[0] == 0x20b, 'Expected PE32+')
require(unpack_from('<H', data, opt + 68)[0] == 11, 'Expected EFI boot service driver')
align, file_align = unpack_from('<II', data, opt + 32)
size = unpack_from('<I', data, opt + 56)[0]
print(f'SectionAlignment={align} FileAlignment={file_align} SizeOfImage={size}')
require(align == file_align == 4096 and size % align == 0, 'Expected 4 KiB alignment')
end = 0
for i in range(count):
    off = table + 40*i
    name, length, va, raw, ptr = unpack_from('<8sIIII', data, off)
    flags = unpack_from('<I', data, off + 36)[0]
    print(name.rstrip(b'\0'), hex(va), hex(ptr), hex(flags))
    require(va >= end and va % align == ptr % align == 0, 'Bad section offset')
    require(ptr + raw <= len(data) and raw % align == 0, 'Invalid raw data')
    require(flags & 0xa0000000 != 0xa0000000, 'Writable executable section')
    end = va + max(length, raw)
    require(end <= size, 'Section outside image')
