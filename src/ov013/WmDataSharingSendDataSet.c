#include "types.h"

typedef struct {
    u16 f0;
    u8 p2[0x806];
    u16 f8;
    u16 fa;
    u16 fc;
    u16 fe;
    u16 f10;
    u16 f12;
    u16 f14;
    u16 f16;
    u16 f18;
    u16 f1a;
    u16 f1c;
} B;

extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32 v);
extern s32 WMi_GetMPReadyAIDs(void);
extern void MIi_CpuClear16(s32 v, void *dst, u32 n);
extern s32 WM_SetMPDataToPortEx(void *cb, void *p, void *q, u32 d, u32 e, u32 f, u32 g);
extern void WmDataSharingSetDataCallback(void);

#pragma opt_common_subs off
void WmDataSharingSendDataSet(B *p, s32 v)
{
    u32 old;
    s32 n;
    s32 h;
    s32 ok;
    s32 idx;
    s32 r;

    old = OS_DisableInterrupts();
    if (*(u16 *)((u8 *)p + (p->f8 << 9)) == 0) {
        ok = WMi_GetMPReadyAIDs();
        h = p->f8;
        n = (h + 1) & 3;
        if (p->f18 == 1) {
            idx = (n + 1) & 3;
        } else {
            idx = n;
        }
        MIi_CpuClear16(0, (u8 *)p + (idx << 9), 0x200);
        *(u16 *)((u8 *)p + (idx << 9)) = p->fe & (ok | 1);
        p->f8 = n;
        *(u16 *)((u8 *)p + (h << 9)) = p->fe;
        if (v == 1) {
            *(u16 *)((u8 *)p + (h << 9)) &= ~1;
        }
        OS_RestoreInterrupts(old);
        r = WM_SetMPDataToPortEx(WmDataSharingSetDataCallback, p, (u8 *)p + (h << 9), p->f14, (u16)(p->fe & ok), p->f16, 1);
        if (r == 7) {
            *(u16 *)((u8 *)p + h * 2 + 0x800) = 0xffff;
            p->fa = (p->fa + 1) & 3;
        } else if (r != 0 && r != 2) {
            p->f1c = 5;
        }
    } else {
        OS_RestoreInterrupts(old);
    }
}
#pragma opt_common_subs reset
