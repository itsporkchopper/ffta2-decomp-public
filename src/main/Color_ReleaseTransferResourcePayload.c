#include "types.h"

typedef struct {
    u32 pad[4];
    u16 f10;
    u8 f12;
    u32 f14;
    u32 f18;
    s32 f1c;
    u32 f20;
} S;

extern void Mem_FreeAny(u32 p);
extern void Heap_FreeById(s32 a, s32 *b);

void Color_ReleaseTransferResourcePayload(S *s)
{
    s->f10 = 0;
    s->f12 = 0;
    s->f14 = 0;
    if (s->f18 != 0) {
        Mem_FreeAny(s->f18);
        s->f18 = 0;
    }
    if (s->f20 != 0) {
        Mem_FreeAny(s->f20);
        s->f20 = 0;
    }
    if (s->f1c != -1) {
        Heap_FreeById(5, &s->f1c);
        s->f1c = -1;
    }
}
