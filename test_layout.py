"""Small synthetic headers for testing the PE layout guard only."""
import subprocess
import sys
import tempfile
from pathlib import Path
from struct import pack_into


def fixture(align=4096, offset=4096, flags=0x60000020):
    data = bytearray(8192)
    pack_into('<I', data, 60, 128)
    pack_into('<4sHH', data, 128, b'PE\0\0', 0x8664, 1)
    pack_into('<H', data, 148, 240)
    pack_into('<H', data, 152, 0x20b)
    pack_into('<II', data, 184, align, align)
    pack_into('<I', data, 208, 8192)
    pack_into('<H', data, 220, 11)
    pack_into('<8sIIII', data, 392, b'.text', 1024, offset, 4096, 4096)
    pack_into('<I', data, 428, flags)
    return data


with tempfile.TemporaryDirectory() as directory:
    path = Path(directory) / 'header.bin'
    for sample, expected in [(fixture(), 0), (fixture(64), 1),
                             (fixture(offset=64), 1), (fixture(flags=0xe0000020), 1)]:
        path.write_bytes(sample)
        result = subprocess.run([sys.executable, 'verify_efi.py', path])
        if result.returncode != expected:
            raise SystemExit('Unexpected verification result')
