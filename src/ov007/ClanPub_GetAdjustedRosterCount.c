#include "types.h"

typedef struct Ent7c { u8 pad[0xd0 - 0xcc]; u8 f4; u8 rest[0x7c - 5]; } Ent7c;
typedef struct Sx {
    u8 pad0[0x82];
    u8 count;
    u8 idx;
    u8 pad1[0xcc - 0x84];
    Ent7c ents[1];
} Sx;

extern u32 UnitList_CollectUnits(u32 a, u32 b, u32 *c, u32 d);

u32 ClanPub_GetAdjustedRosterCount(Sx *a, s32 i)
{
    u32 buf[24];
    u32 r = UnitList_CollectUnits(7, 0, buf, 0x18);
    if (i == -1) {
        return r;
    }
    if (i < 0) {
        return r;
    }
    if (i >= a->count) {
        return r;
    }
    return r + a->ents[i].f4;
}
