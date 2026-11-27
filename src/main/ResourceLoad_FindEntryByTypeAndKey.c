#include "types.h"
#pragma opt_strength_reduction off
#pragma opt_lifetimes off

typedef struct E {
    u8 type;
    u8 st;
    u8 pad[2];
    u32 v;
    u32 w;
    u32 x;
} E;

extern s32 strcmp(u32 a, u32 b);

E *ResourceLoad_FindEntryByTypeAndKey(u8 *o, u32 type, u32 key)
{
    E *t;
    E *e;
    s32 i;
    u32 ty;
    if (o == 0) return 0;
    i = 0;
    goto cond;
body:
    t = (E *)(o + 0x94);
    e = &t[i];
    ty = t[i].type;
    if (ty == type) {
        if (e->st != 1 && e->st != 2 && e->st != 4) {
            switch (ty) {
            case 0: case 1: case 2:
                if (strcmp(key, e->v) == 0) return e;
                break;
            case 6:
                if (key == e->v) return e;
                break;
            case 8:
                if (key == e->v) return e;
                break;
            case 11:
                return e;
            case 12:
                if (key == e->v) return e;
                break;
            }
        }
    }
    i++;
cond:
    if (i < o[0x85]) goto body;
    return 0;
}
