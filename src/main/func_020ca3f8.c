#include "types.h"

typedef struct { u16 h0, h2, h4, h6, h8, ha, hc, he; u8 b10, b11, b12, b13; u16 h14; s16 h16; } D;
extern D data_02131420;
extern u32 func_020ca450(void);

s32 func_020ca3f8(u8 *a, u8 *b)
{
    D *d = &data_02131420;
    if (d->b10 == 0) return 0;
    if (func_020ca450() == 0) {
        *a = 0;
        *b = 0;
        return 0;
    }
    *a = d->hc;
    *b = d->he;
    return 1;
}
