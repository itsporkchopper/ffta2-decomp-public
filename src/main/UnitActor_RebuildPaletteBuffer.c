#include "types.h"

extern void MI_CpuCopy8(u32 a, u32 b, u32 c);
extern void func_0205def4(void *n, u32 x);

typedef struct {
    u8 pad[0x6ad];
    u8 f0 : 1;
    u8 fa : 1;
    u8 f2 : 1;
    u8 fb : 1;
} S;

typedef struct {
    u8 pad[0xd8];
    u16 d8;
    u16 da;
    u8 pad2[0xe4 - 0xdc];
    u32 e4;
    u32 e8;
    u16 ec;
} N;

static inline BOOL nof(u8 *s)
{
    return ((volatile S *)(s + 0x2000))->fa == 0;
}

void UnitActor_RebuildPaletteBuffer(u8 *s, N *n)
{
    u32 x;
    if (nof(s) || n->d8 == 1) {
        if ((n->da & 0x2080) != 0 || n->d8 == 1) {
            x = ((S *)(s + 0x2000))->fb ? 0x1f : 0;
            MI_CpuCopy8(n->e8, n->e4, n->ec);
            n->da &= ~0x200;
            func_0205def4(n, (u8)x);
            return;
        }
        MI_CpuCopy8(n->e8, n->e4, n->ec);
        return;
    }
    MI_CpuCopy8(n->e8, n->e4, n->ec);
}
