#!/usr/bin/env python3
"""Fill the header CRC fields that dsd cannot compute without the ARM7 BIOS.

The secure area CRC (header 0x6C) covers ROM offsets 0x4000-0x7FFF
with encryption applied to the first 0x800 bytes. If that prefix is
unchanged, the CRC delta comes entirely from the changed plaintext suffix.
Apply this delta to the original cartridge CRC, then update the header CRC.
"""
from __future__ import annotations
import hashlib
import struct
import sys

GAME_CODE = b"A6FE"
SECURE_START = 0x4000
SECURE_END = 0x8000
SECURE_PREFIX_SHA1 = "cab24da084782faf7ee2d102993c9639e6e69574"
SECURE_AREA_DUMP_CRC = 0xD978
SECURE_AREA_CARTRIDGE_CRC = 0x14F4


def crc16(data: bytes) -> int:
    crc = 0xFFFF
    for b in data:
        crc ^= b
        for _ in range(8):
            crc = (crc >> 1) ^ 0xA001 if crc & 1 else crc >> 1
    return crc


def secure_area_crc(head: bytes) -> int | None:
    if len(head) < SECURE_END or head[0x0C:0x10] != GAME_CODE:
        return None
    if struct.unpack_from("<I", head, 0x20)[0] != SECURE_START:
        return None
    if hashlib.sha1(head[SECURE_START:SECURE_START + 0x800]).hexdigest() != SECURE_PREFIX_SHA1:
        return None
    # The two equal-size CRCs cancel the initial value and unchanged prefix.
    delta = SECURE_AREA_DUMP_CRC ^ crc16(head[SECURE_START:SECURE_END])
    return SECURE_AREA_CARTRIDGE_CRC ^ delta


def main() -> int:
    if len(sys.argv) != 2:
        print("usage: fix_header.py <rom.nds>", file=sys.stderr)
        return 2
    path = sys.argv[1]
    with open(path, "r+b") as f:
        head = bytearray(f.read(SECURE_END))
        checksum = secure_area_crc(head)
        if checksum is not None:
            struct.pack_into("<H", head, 0x6C, checksum)
        else:
            print("fix_header: secure area layout or encrypted prefix differs from original, leaving its CRC unset",
                  file=sys.stderr)
        struct.pack_into("<H", head, 0x15E, crc16(head[:0x15E]))
        f.seek(0)
        f.write(head[:0x160])
    return 0


if __name__ == "__main__":
    sys.exit(main())
