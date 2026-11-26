#include "types.h"

typedef struct { u8 pad[0x9e]; s16 a9e; u8 pad2[2]; s16 aa2; s16 aa4; s16 aa6; s16 aa8; } T;

extern u32 MenuWidget_GetListContentKind(u32 a);

static inline u32 calc(T *t)
{
    if (t == 0) {
        return 0;
    }
    return t->a9e * (t->aa6 + t->aa4) + (t->aa8 + t->aa2);
}

u32 MenuWidget_GetListPayloadValue(u8 *p)
{
    T *t;
    u32 cur;
    if (p == 0) {
        return 0;
    }
    t = *(T **)(p + 0x1d8);
    if (t == 0) {
        return 0;
    }
    cur = calc(t);
    switch (MenuWidget_GetListContentKind(p[0x88])) {
    case 0:
        return ((u16 *)*(u32 *)(p + 0x90))[cur];
    case 1:
    case 2:
        return *(u8 *)(cur + *(u32 *)(p + 0x90));
    default:
        return 0;
    }
}
