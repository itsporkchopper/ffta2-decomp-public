#include "types.h"

typedef struct {
    u8 p0[0x808];
    u16 f8;
    u8 pa[4];
    u16 fe;
    u16 f10;
    u8 p12[6];
    u16 f18;
} B;

extern u32 WmGetSharedDataAddress(B *b, u32 v, u32 base, u32 n);
extern void MIi_CpuCopy16(void *src, void *dst, u32 n);
extern void MIi_CpuClear16(s32 v, void *dst, u32 n);
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32 v);

#pragma opt_common_subs off
void WmDataSharingReceiveData(B *b, u32 s, void *q)
{
    u16 bit;
    u32 fe;
    s32 h;
    void *r;
    u32 old;

    bit = 1 << s;
    fe = b->fe;
    if (!(fe & bit)) {
        return;
    }
    h = b->f8;
    if (!(*(u16 *)((u8 *)b + (h << 9)) & bit)) {
        if (b->f18 != 1) {
            return;
        }
        h = (h + 1) & 3;
        if (!(*(u16 *)((u8 *)b + (h << 9)) & bit)) {
            return;
        }
    }
    r = (void *)WmGetSharedDataAddress(b, fe, (u32)b + (h << 9) + 4, s);
    if (q != 0) {
        MIi_CpuCopy16(q, r, b->f10);
    } else {
        MIi_CpuClear16(0, r, b->f10);
    }
    old = OS_DisableInterrupts();
    *(u16 *)((u8 *)b + (h << 9)) &= ~bit;
    *(u16 *)((u8 *)b + 2 + (h << 9)) |= bit;
    OS_RestoreInterrupts(old);
}
#pragma opt_common_subs reset
