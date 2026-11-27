#include "types.h"

typedef struct {
    u8 pad0[0x44];
    u16 h44[5];
} Sub;

typedef struct {
    Sub *p0;
    u8 pad4[0x5c - 4];
    u16 h5c[5];
    u16 h66;
    u16 h68;
    u16 h6a;
    u8 b6c;
    u8 b6d;
    u8 b6e;
    u8 b6f;
} Ent;

typedef struct {
    u8 pad0[8];
    Ent *e8;
    Ent *ec;
    void *p10;
    u8 pad14[4];
    void *p18;
    u8 pad1c[0x24 - 0x1c];
    u8 b24[0x144 - 0x24];
    s8 b144;
    s8 b145;
    s8 b146;
    s8 b147;
} G;

extern G gMenuUnitListRuntimeHeader;
extern s32 UnitList_CollectUnits(s32, s32, void *, s32);
extern void MI_CpuFill8(void *, s32, s32);
extern s32 UnitSort_GetComparator(s32);
extern void Array_SortRecordsWithWorkspace(void *, void *, s32, s32, s32);
extern void *Mem_AllocFromHeap(s32, s32, s32, s32);
extern void *MenuSprites_GetAnimationManager(void);
extern s32 PartyMenu_GetEntryMode(void);
extern void ItemInfo_SetUnit(void *);
extern void ItemInfo_ShowEquipment(s32);
extern u32 Unit_GetProperty(void *, s32);

#pragma opt_lifetimes off
void MenuUnitList_BuildEntries(s32 arg) {
    G *g = &gMenuUnitListRuntimeHeader;
    u32 src[24];
    u32 dst[24];
    u8 buf[0x64];
    s32 size;
    s32 sg;
    s32 m;
    Ent *e;
    s32 i;
    g->b145 = UnitList_CollectUnits(6, 0, src, 0x18);
    g->b144 = 0;
    MI_CpuFill8(dst, 0, 0x60);
    i = 0;
    goto c1;
b1:
    dst[i] = src[i];
    i++;
c1:
    if (i < g->b145) goto b1;
    Array_SortRecordsWithWorkspace(buf, dst, 4, g->b145, UnitSort_GetComparator(1));
    m = (g->b145 + 2) * 0x70;
    size = m; sg = m < 0 ? 0 : (size = m, 1);
    g->e8 = Mem_AllocFromHeap(7, size >= 0 ? size : -size, 2, sg);
    MI_CpuFill8(g->e8, 0, size);
    g->p10 = MenuSprites_GetAnimationManager();
    i = 0;
    g->p18 = 0;
    g->ec = 0;
    e = g->e8;
    goto c2;
b2:
    e->p0 = (Sub *)dst[i];
    e->b6e = i % 6;
    e->b6f = (i / 6) * 2 + 2;
    if (e->p0 != 0) {
        s32 j = 0;
        goto c3;
b3:
        e->h5c[j] = e->p0->h44[j];
        j++;
c3:
        if (j < 5) goto b3;
        e->h68 = Unit_GetProperty(e->p0, 0x28);
        e->h6a = Unit_GetProperty(e->p0, 0x29);
    }
    i++;
    e++;
c2:
    if (i < g->b145) goto b2;
    if (PartyMenu_GetEntryMode() == 1) {
        Ent *x = (Ent *)((u8 *)g->e8 + g->b145 * 0x70);
        x->p0 = (Sub *)g->b24;
        x->b6e = 0;
        x->b6f = 0;
        g->ec = x;
        g->b144 = g->b145;
        g->b145 = g->b145 + 1;
    }
    ItemInfo_SetUnit(*(void **)((u8 *)g->e8 + g->b144 * 0x70));
    ItemInfo_ShowEquipment(-1);
    g->b146 = 0;
    if (arg > g->b145) arg = g->b145;
    g->b147 = arg;
}
