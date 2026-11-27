#include "types.h"

typedef struct {
    u8 pad[0x21c];
    u8 b21c;
    u8 b21d;
} X;

typedef struct {
    u32 f0;
    u32 f4;
    X *f8;
} P;

extern P *EfxCommon_FindHandleEntry(u32);

void EfxCommon_SetSequenceArguments(u32 a, u8 b, u8 c)
{
    P *p = EfxCommon_FindHandleEntry(a);

    if (p != 0 && p->f8 != 0) {
        p->f8->b21c = b;
        p->f8->b21d = c;
    }
}
