#include "types.h"

typedef struct {
    u8 pad[0xa8];
    s32 b0 : 1;
    s32 b1 : 1;
    s32 b2 : 1;
    s32 b3 : 1;
    s32 b4 : 1;
    s32 b5 : 1;
    s32 b6 : 1;
    s32 b7 : 1;
} S;
extern S *gClanPubWindow;
extern u32 func_ov007_02134378(S *s, s32 a, u32 b, u32 c);
extern void *func_ov007_02133f48(S *s);
extern void MI_CpuCopy8(void *src, void *dst, u32 n);

u32 ClanPub_CopyWorkingEntrySlots(u32 a, u32 b)
{
    u32 r = func_ov007_02134378(gClanPubWindow, -1, a, b);
    if (gClanPubWindow->b7) {
        void *q = func_ov007_02133f48(gClanPubWindow);
        MI_CpuCopy8(q, (u8 *)gClanPubWindow + 0xac, 0x20);
        gClanPubWindow->b7 = 0;
    }
    return r;
}
