#include "types.h"

typedef struct {
    u16 id;
    u8 pad[0x22];
    u8 pad24 : 7;
    u8 a7 : 1;
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 b3 : 1;
    u8 b4 : 1;
} Ent;

extern Ent *ItemData_GetRecord(u32 a);

u32 ItemMenu_GetItemCategory(u32 a)
{
    Ent *e;
    u32 id;
    s32 ok;
    if (a != 0 && a < 0x19c) ok = 1; else ok = 0;
    if (ok != 0) {
        e = ItemData_GetRecord(a);
    } else {
        if (a >= 0x19c && a < 0x1af) ok = 1; else ok = 0;
        if (ok != 0) return 7;
        return 9;
    }
    if (e->b0 == 1 || e->b1 == 1) return 0;
    if (e->b2 == 1 || e->b4 == 1) return 1;
    if (e->b3 == 1 || e->a7 == 1) return 2;
    id = e->id;
    if (id != 0x1b && id != 0x1c && id != 0x1d) goto n1;
    return 3;
n1:
    if (id != 0x1e && id != 0x1f && id != 0x20) goto n2;
    return 4;
n2:
    if (id == 0x1a) return 5;
    return 6;
}
