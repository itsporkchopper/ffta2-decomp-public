#include "types.h"
typedef struct { u32 f0; u32 f4; u32 f8; u8 pad[0x10]; u32 f1c; u32 f20; u8 pad2[4]; } Ent;
typedef struct { u32 f0; u32 f4; u32 f8; u32 fc; } P;
extern Ent gMenuGraphicsFirstUnitPreviewState[];
extern struct { u8 pad[0x1c]; u32 f1c; } gMenuGraphicsSharedSubObjResource5LoadPrefix;
extern struct { u8 pad[0x18]; u32 f18; } gMenuGraphicsUnitStripObjPaletteResource;
extern struct { u8 pad[0x76e]; u8 f76e; } gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix;
extern u32 Unit_GetProperty(u32, s32);
extern void MenuGraphics_QueueUnitResourceTransfers(P *);
extern u32 G2S_GetBG2ScrPtr(void);
extern void MI_CpuCopy8(void *, u32, s32);
extern void Unit_AppendIndexToSavedByteList(u32);
static inline BOOL t1(u32 a) { return (Unit_GetProperty(a, 8) & 1) != 0; }
static inline BOOL t4(u32 a) { return (Unit_GetProperty(a, 8) & 4) != 0; }
#pragma opt_strength_reduction off
#pragma opt_loop_invariants off
void MenuGraphics_AppendUnitPreview(u32 a, s32 b) {
    u16 m[5][4];
    P p;
    s32 i;
    s32 r;
    s32 c;
    s32 n;
    if (t1(a)) return;
    if (t4(a)) return;
    i = 0;
    goto cond;
body:
    {
        Ent *e = &gMenuGraphicsFirstUnitPreviewState[i];
        if (e->f0 != 0) goto next;
        e->f4 = a;
        if (i == 0 || b != 0) {
            p.f4 = a;
            p.f8 = gMenuGraphicsSharedSubObjResource5LoadPrefix.f1c + 0x1680;
            p.fc = gMenuGraphicsUnitStripObjPaletteResource.f18 + 0xa0;
            MenuGraphics_QueueUnitResourceTransfers(&p);
            e->f0 = 2;
        } else {
            e->f0 = 1;
        }
        e->f8 = 0;
        e->f20 = 0;
        e->f1c = gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f76e * 0x280 + 0x20;
        n = gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f76e * 20;
        i += 2;
        r = 0;
        goto rc;
    rb:
        c = 0;
        goto cc;
    cb:
        n++;
        m[r][c] = n | (i << 12);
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
        Unit_AppendIndexToSavedByteList(a);
        gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f76e++;
        return;
    }
next:
    i++;
cond:
    if (i < 6) goto body;
}
