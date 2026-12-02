#!/usr/bin/env python3
"""Battle laws from a user-supplied ROM (docs/mechanics/law.md).

    python3 tools/laws.py list   [--rom ROM] [--desc]   law id, formations using it,
                                   label (and the description sentence)
    python3 tools/laws.py quests [--rom ROM]   quest -> formation -> law
    python3 tools/laws.py check  [--rom ROM]   range checks; exit 1 on a failure

A battle's law is byte 0 of its formation header, entry 2*F of
system/rom/entrydata.pak (ResourceLoad_BeginEntryDataPairLoads loads files
2*id and 2*id+1; EventScript_GetEntryDataHeaderValue selector 3 returns
header byte 0). UiWindow_HandleBattleStartTextSequenceMessage copies it to
save byte variable 0x172, which battle/low/low000.sbn switches on. Quest q
uses formation SystemData table 10 record q +0x00 (EntryResourceRecord.
resourceId; ClanPub_BeginEntryResourceLoads). The law's name is message
0x36b0 + id = group 14, index id (EventScript_StartSavedSubDisplaySetup,
UiWindow_BuildBattleStartTextSequence) and its description 0xa410 + id =
group 42 (UiWindow_BuildBattleStartTextSequence); id 0 is no law.

Checked in the emulator (2026-11-28): the first pub quest's live header
equals formation 2, byte 0 = 1, and the battle showed the law named by
message 0x36b1. Names are read from the ROM and printed, never stored.
"""
from __future__ import annotations

import argparse
import collections
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import ffta2fs  # noqa: E402
import ffta2text  # noqa: E402

LAW_MESSAGE_GROUP = 14        # 0x36b0 / 1000
LAW_DESC_GROUP = 42           # 0xa410 / 1000
QUEST_TABLE = 10              # SystemData table 10, 8-byte EntryResourceRecord
QUESTS = 512


def formation_laws(fs) -> list[int]:
    ed = fs.pak("system/rom/entrydata_rom.idx", "system/rom/entrydata.pak")
    return [ed.read(2 * f)[0] for f in range(ed.count() // 2)]


def quest_formations(fs) -> list[int]:
    sd = fs.pak("system/rom/sysdata_rom.idx", "system/rom/sysdata.pak")
    t = sd.read(QUEST_TABLE)
    return [struct.unpack_from("<H", t, 8 * q)[0] for q in range(QUESTS)]


def law_names(fs, group: int = LAW_MESSAGE_GROUP) -> list[str]:
    pak = fs.pak("system/rom/JD_message_rom_0.idx", "system/rom/JD_message_0.pak")
    cs = ffta2text.rom_charset(fs)
    recs = ffta2text.parse_table(pak.read(group), 0)
    return [ffta2text.decode(r.raw, cs)[0] for r in recs]


def main(argv=None) -> int:
    ap = argparse.ArgumentParser(description="Battle laws from a user-supplied ROM.")
    ap.add_argument("op", choices=["list", "quests", "check"])
    ap.add_argument("--rom", default=None)
    ap.add_argument("--desc", action="store_true", help="list: add the description")
    a = ap.parse_args(argv)
    fs = ffta2fs.open_rom(a.rom)
    laws = formation_laws(fs)
    if a.op == "list":
        names = law_names(fs)
        uses = collections.Counter(laws)
        desc = law_names(fs, LAW_DESC_GROUP) if a.desc else []
        for i, name in enumerate(names):
            print(f"{i:3d}  {uses.get(i, 0):3d} formations  {name}")
            if a.desc and i < len(desc):
                print("       " + " ".join(desc[i].split()))
        return 0
    quests = quest_formations(fs)
    if a.op == "quests":
        for q, f in enumerate(quests):
            if f < len(laws):
                print(f"quest {q:3d}  formation {f:3d}  law {laws[f]}")
        return 0
    names = law_names(fs)
    fails = []
    if len(law_names(fs, LAW_DESC_GROUP)) != len(names):
        fails.append("label and description counts differ")
    if any(x >= len(names) for x in laws):
        fails.append(f"formation law ids above {len(names) - 1}")
    if any(f >= len(laws) for f in quests):
        fails.append(f"quest formation ids above {len(laws) - 1}")
    print(f"{len(laws)} formations, {len(names)} law names, "
          f"{sum(1 for x in laws if x == 0)} formations without a law; "
          + ("FAIL: " + "; ".join(fails) if fails else "ok"))
    return 1 if fails else 0


if __name__ == "__main__":
    sys.exit(main())
