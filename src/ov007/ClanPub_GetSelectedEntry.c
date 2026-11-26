#include "types.h"

typedef struct Ent7c { u8 pad[0x7c]; } Ent7c;
typedef struct Sx {
    u8 pad0[0x82];
    u8 count;
    u8 idx;
    u8 pad1[0xcc - 0x84];
    Ent7c ents[1];
} Sx;

Ent7c *ClanPub_GetSelectedEntry(Sx *a)
{
    if (a == 0) {
        return 0;
    }
    if (a->idx >= a->count) {
        return 0;
    }
    return &a->ents[a->idx];
}
