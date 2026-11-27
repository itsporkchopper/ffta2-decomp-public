#include "types.h"

typedef struct {
    u8 pad0[0x1ec];
    u8 f1ec;
    u8 f1ed;
    u8 pad1ee[4];
    u16 lo : 8;
    u16 b8 : 1;
} Obj;

typedef struct {
    u32 id;
    u32 f4;
    u32 f8;
    Obj *fc;
    u8 pad10[8];
    s8 f18;
    u8 pad19[3];
} Slot;

extern Slot gEfxMapHandleEntries[8];

#pragma opt_strength_reduction off
s32 EfxMap_GetHandleStatus(u32 id)
{
    s32 i;
    Slot *s;

    i = 0;
    goto c;
b:
    s = &gEfxMapHandleEntries[i];
    if (s->id == 0) return 0;
    if (s->id == id) {
        switch (s->f18) {
        case 0:
            return 0;
        case 1:
        case 2:
        case 3:
        case 4:
            return 1;
        case 5:
            return 2;
        case 7:
            return 5;
        default:
            break;
        }
        if (s->fc == 0) return 0;
        if (s->fc->b8 == 0) return 1;
        switch (s->fc->f1ed) {
        case 0:
            return 4;
        case 1:
            return 3;
        case 2:
            return 3;
        case 3:
            return 5;
        case 4:
            return 4;
        case 5:
            return 4;
        case 6:
            return 4;
        case 7:
            return 3;
        default:
            return 1;
        }
    }
    i++;
c:
    if (i < 8) goto b;
    return 0;
}
