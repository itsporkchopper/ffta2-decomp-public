#include "types.h"

typedef struct E {
    u8 type;
    u8 st;
    u8 pad[2];
    u32 v;
    u32 w;
    u32 x;
} E;

extern const u32 data_021316c0[];
extern E *func_020e4dd8(u8 *o, u32 type, u32 key);

u32 func_020e4ed4(u8 *o, u32 type, u32 key)
{
    E *e;
    if (type == 6) {
        u32 i = (u16)key;
        if (i < 3) return data_021316c0[i];
    }
    e = func_020e4dd8(o, type, key);
    if (e == 0) return 0;
    return e->w;
}
