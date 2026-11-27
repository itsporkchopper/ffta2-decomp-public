#include "types.h"
typedef struct { u32 f0; u32 f4; u32 f8; u32 fc; u32 f10; u32 f14; u32 f18; u32 f1c; u32 f20; u8 pad[4]; } Ent;
typedef struct { u8 pad[0xa]; u16 fa; } Obj;
extern Ent gMenuGraphicsFirstUnitPreviewState[];
extern struct { u8 pad[0x76e]; u8 f76e; } gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix;
extern u32 Unit_GetProperty(Obj *, s32);
extern u32 MenuGraphics_BeginUnitResourceRead(u32, u32 *, u32 *, s32);
extern u32 G2S_GetBG2ScrPtr(void);
extern void MI_CpuCopy8(void *, u32, s32);
static inline BOOL t1(Obj *a) { return (Unit_GetProperty(a, 8) & 1) != 0; }
#pragma opt_strength_reduction off
#pragma opt_loop_invariants off
void MenuGraphics_BeginUnitBg2ImageLoad(Obj *a) {
    u16 m[5][4];
    s32 i;
    s32 r;
    s32 c;
    s32 n;
    if ((a->fa & 0x100) == 0) return;
    if (t1(a)) return;
    i = 0;
    goto cond;
body:
    {
        Ent *e = &gMenuGraphicsFirstUnitPreviewState[i];
        if (e->f0 != 0) goto next;
        e->f4 = (u32)a;
        e->f0 = 3;
        e->f18 = MenuGraphics_BeginUnitResourceRead(e->f4, &e->f10, &e->f14, 0);
        e->f20 = 0x4a000;
        e->f1c = gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f76e * 0x280 + 0x20;
        n = gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f76e * 20;
        r = 0;
        goto rc;
    rb:
        c = 0;
        goto cc;
    cb:
        n++;
        m[r][c] = n | ((i + 2) << 12);
        c++;
    cc:
        if (c < 4) goto cb;
        r++;
    rc:
        if (r < 5) goto rb;
        MI_CpuCopy8(m[0], G2S_GetBG2ScrPtr() + (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f76e * 5 + 0x81) * 2, 8);
        MI_CpuCopy8(m[1], G2S_GetBG2ScrPtr() + (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f76e * 5 + 0xa1) * 2, 8);
        MI_CpuCopy8(m[2], G2S_GetBG2ScrPtr() + (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f76e * 5 + 0xc1) * 2, 8);
        MI_CpuCopy8(m[3], G2S_GetBG2ScrPtr() + (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f76e * 5 + 0xe1) * 2, 8);
        MI_CpuCopy8(m[4], G2S_GetBG2ScrPtr() + (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f76e * 5 + 0x101) * 2, 8);
        gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f76e++;
        return;
    }
next:
    i++;
cond:
    if (i < 6) goto body;
}
