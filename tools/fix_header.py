#!/usr/bin/env python3
"""Fill the header CRC fields that dsd cannot compute without the ARM7 BIOS.

The secure area CRC (header 0x6C) is a CRC-16 over the *encrypted* secure
area, which needs the BIOS Blowfish key. It depends only on the secure area
contents (ROM 0x4000-0x7FFF), so when those bytes are the original ones the
CRC is the original value. We verify that by hash before writing it, then
recompute the header CRC (0x15E) over header bytes 0x000-0x15D.
"""
from __future__ import annotations
import hashlib
import struct
import sys

SECURE_AREA_SHA1 = "c1d09ba8de67bc3db9e75af0f9900456395ef55d"
SECURE_AREA_CRC = 0x14F4


def crc16(data: bytes) -> int:
    crc = 0xFFFF
    for b in data:
        crc ^= b
        for _ in range(8):
            crc = (crc >> 1) ^ 0xA001 if crc & 1 else crc >> 1
    return crc


def main() -> int:
    if len(sys.argv) != 2:
        print("usage: fix_header.py <rom.nds>", file=sys.stderr)
        return 2
    path = sys.argv[1]
    with open(path, "r+b") as f:
        head = bytearray(f.read(0x8000))
        if hashlib.sha1(head[0x4000:0x8000]).hexdigest() == SECURE_AREA_SHA1:
            struct.pack_into("<H", head, 0x6C, SECURE_AREA_CRC)
        else:
            print("fix_header: secure area differs from original; leaving its CRC unset",
                  file=sys.stderr)
        struct.pack_into("<H", head, 0x15E, crc16(head[:0x15E]))
        f.seek(0)
        f.write(head[:0x160])
    return 0


if __name__ == "__main__":
    sys.exit(main())
