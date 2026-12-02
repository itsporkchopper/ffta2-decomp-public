#!/usr/bin/env python3
"""Verify and remove the coincidental ARM9 relocation in the FX sin/cos table.

Run from the checkout root. --check verifies the proof and exits 1 if the
legacy record remains. --apply removes exactly that record.
"""

import argparse
import fcntl
import math
from pathlib import Path
import re
import stat
import struct
from tempfile import NamedTemporaryFile


ARM9_BASE = 0x02000000
TABLE_START = 0x02114774
ANGLE_COUNT = 4096
SITE = 0x021155DC
WORD = 0x027E0FCE
RECORD = b"from:0x021155dc kind:load to:0x027e0fce module:dtcm\n"
FROM = re.compile(rb"^[ \t]*from:[ \t]*(0x[0-9a-f]+)(?=\s|$)", re.I)


def verify_table(path):
    with path.open("rb") as image:
        image.seek(TABLE_START - ARM9_BASE)
        actual = image.read(ANGLE_COUNT * 4)
    expected = tuple(round(function(angle * math.tau / ANGLE_COUNT) * 4096)
                     for angle in range(ANGLE_COUNT) for function in (math.sin, math.cos))
    if actual != struct.pack(f"<{ANGLE_COUNT * 2}h", *expected):
        raise ValueError("the original sine/cosine table differs from the generated FX12 pairs")
    word, = struct.unpack_from("<I", actual, SITE - TABLE_START)
    if word != WORD:
        raise ValueError(f"unexpected packed word at {SITE:#010x}")


def corrected_relocations(path):
    lines = path.read_bytes().splitlines(keepends=True)
    records = []
    for line in lines:
        address = FROM.match(line)
        if address and int(address[1], 16) == SITE:
            records.append(line)
    if not records:
        return None
    if records != [RECORD]:
        raise ValueError(f"unexpected or duplicate relocation record at {SITE:#010x}")
    lines.remove(RECORD)
    return b"".join(lines)


def apply_correction(path):
    content = corrected_relocations(path)
    if content is None:
        return False
    with NamedTemporaryFile(mode="wb", dir=path.parent, delete=False) as temporary:
        candidate = Path(temporary.name)
        try:
            temporary.write(content)
            temporary.close()
            candidate.chmod(stat.S_IMODE(path.stat().st_mode))
            candidate.replace(path)
        finally:
            candidate.unlink(missing_ok=True)
    return True


def main():
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    action = parser.add_mutually_exclusive_group(required=True)
    action.add_argument("--check", action="store_true", help="verify the table and check that the record is gone")
    action.add_argument("--apply", action="store_true", help="verify and remove the legacy record")
    args = parser.parse_args()

    relocations = Path("config/usa/arm9/relocs.txt")
    try:
        verify_table(Path("extract/usa/arm9/arm9.bin"))
        if args.check:
            pending = corrected_relocations(relocations) is not None
        else:
            with Path("build/.delinks.lock").open("a") as lock:
                fcntl.flock(lock, fcntl.LOCK_EX)
                removed = apply_correction(relocations)
    except (OSError, ValueError) as error:
        parser.error(str(error))

    print(f"Verified {ANGLE_COUNT} original FX12 sine/cosine pairs and packed word {WORD:#010x}.")
    if args.check and pending:
        print(f"Legacy relocation at {SITE:#010x} remains.")
        return 1
    if args.apply and removed:
        print(f"Removed the relocation record at {SITE:#010x}.")
    else:
        print(f"The relocation at {SITE:#010x} is absent.")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
