#include "types.h"

typedef struct { u8 pad[0x24]; u8 lo : 4; u8 f : 1; } E;
typedef struct { u16 f0; u16 f2; } R;
extern E *ItemData_GetRecord(u32);
extern R *func_020cb444(u32);

s32 ItemMenu_CanSellItem(u32 a)
{
    s32 f;
    if (a != 0 && a < 0x19c) f = 1; else f = 0;
    if (f != 0) {
        E *e = ItemData_GetRecord(a);
        if (e != 0) {
            if (e->f == 1) return 1;
        }
        return 0;
    }
    if (a >= 0x1af && a < 0x1af + 0xcc) f = 1; else f = 0;
    if (f != 0) {
        R *r = func_020cb444(a);
        if (r != 0) {
            if (r->f2 == 0) return 0;
        }
        return 1;
    }
    return 1;
}
