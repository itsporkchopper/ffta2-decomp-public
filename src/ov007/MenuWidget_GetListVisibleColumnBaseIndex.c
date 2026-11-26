#include "types.h"

typedef struct { u8 pad[0x9e]; s16 a9e; u8 pad2[2]; s16 aa2; s16 aa4; s16 aa6; s16 aa8; } T;

static inline s32 calc(T *t)
{
    if (t == 0) {
        return 0;
    }
    return t->a9e * t->aa6 + (t->aa8 + t->aa2);
}

s32 MenuWidget_GetListVisibleColumnBaseIndex(u8 *p)
{
    T *t;
    if (p == 0) {
        return 0;
    }
    t = *(T **)(p + 0x1d8);
    if (t == 0) {
        return 0;
    }
    return calc(t);
}
