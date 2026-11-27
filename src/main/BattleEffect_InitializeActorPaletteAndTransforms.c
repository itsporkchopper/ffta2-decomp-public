#include "types.h"
#pragma opt_strength_reduction off
#pragma opt_propagation off
#pragma opt_loop_invariants off
#pragma optimization_level 2

typedef struct { u32 f0; u16 *f4; u16 *f8; u32 fc; u32 f10; } C;
typedef struct O {
    u8 p[0xfc];
    u8 f_fc;
    u8 f_fd;
    u8 b0 : 1;
    u8 b1 : 1;
} O;
typedef struct {
    u8 p0[4];
    u8 *f4;
    u8 p8[8];
    O *f10;
    u8 p14[0x208];
    C e[0x12];
} S;
extern u32 gBattleEffectActorPaletteTransfersEnabled;
extern struct {
    u8 pad[0x1ef];
    u8 n;
} *gEfxCurrentInstance;
extern u8 gBattleEffectActorPaletteRefreshRequestStorage[];

extern s32 Battle_GetContext(void);
extern s32 EfxElement_InitializeCommonState(u8 *, s32, s32);
extern void MI_CpuFill8(void *, u32, u32);
extern void MI_CpuCopy8(void *, void *, u32);
extern s32 Efx_GetAttachmentBattleSlot(s32);
extern s32 Efx_GetIndexedAttachmentBattleSlot(s32);
extern s32 Unit_GetByBattleSlot(s32);
extern u32 UnitActor_FindByUnit(void *, u32);
extern void UnitActor_SetPivot(u32, u32, s32);
extern u32 UnitActor_GetPaletteData(void *, u32, void *);
extern void *Mem_AllocByCategory(u32, u32);
extern u32 UnitActor_GetPaletteAddress(u32);
extern void UnitActor_SetPaletteUpdatesEnabled(u32, u32);
extern void BattleEffect_UpdateActorPaletteAndTransforms(S *);

static inline void add(S *s, O *o, u8 *g, u32 idx, u32 h)
{
    void *tmp;
    s->e[idx].f0 = h;
    UnitActor_SetPivot(h, 0, -8);
    if (o->f_fd == 1 && o->b1 == 0) {
        s->e[idx].fc = UnitActor_GetPaletteData(g + 0x1b8 + 0x9c00, h, &tmp);
        s->e[idx].f8 = Mem_AllocByCategory(s->e[idx].fc, 0);
        MI_CpuFill8(s->e[idx].f8, 0, s->e[idx].fc);
        s->e[idx].f10 = UnitActor_GetPaletteAddress(h);
        if (gBattleEffectActorPaletteTransfersEnabled != 0) UnitActor_SetPaletteUpdatesEnabled(h, 0);
        s->e[idx].f4 = Mem_AllocByCategory(s->e[idx].fc, 0);
        MI_CpuCopy8(tmp, s->e[idx].f4, s->e[idx].fc);
    }
}

u32 BattleEffect_InitializeActorPaletteAndTransforms(S *s, s32 a, s32 b)
{
    u32 n;
    u32 x;
    O *o;
    u8 *g;
    s32 i;
    u32 h;
    u32 h4;
    u32 x3;
    u32 x4;
    u32 z;
    u32 z7;
    u32 z8;

    g = (u8 *)Battle_GetContext();
    if (EfxElement_InitializeCommonState((u8 *)s, a, b) == 0) return 0;
    o = s->f10;
    MI_CpuFill8(s->e, 0, 0x168);
    MI_CpuFill8(gBattleEffectActorPaletteRefreshRequestStorage, 0, 0x14);
    switch (o->f_fc) {
    case 0:
        n = 0;
        h = *(u32 *)(g + 0xc358);
        goto c0;
    b0:
        add(s, o, g, n, h);
        h = *(u32 *)h;
        n++;
    c0:
        if (h == 0) break;
        goto b0;
    case 1:
        x = UnitActor_FindByUnit(g + 0x1b8 + 0x9c00, Unit_GetByBattleSlot(Efx_GetAttachmentBattleSlot(*(s8 *)(s->f4 + 0x10b))));
        if (x == 0) break;
        add(s, o, g, 0, x);
        break;
    case 2:
        x = UnitActor_FindByUnit(g + 0x1b8 + 0x9c00, Unit_GetByBattleSlot(Efx_GetIndexedAttachmentBattleSlot(*(s8 *)(s->f4 + 0x10b))));
        if (x == 0) break;
        add(s, o, g, 0, x);
        break;
    case 3:
        n = Efx_GetAttachmentBattleSlot(*(s8 *)(s->f4 + 0x10b));
        x = Efx_GetIndexedAttachmentBattleSlot(*(s8 *)(s->f4 + 0x10b));
        n = Unit_GetByBattleSlot(n);
        x = Unit_GetByBattleSlot(x);
        x3 = UnitActor_FindByUnit(g + 0x1b8 + 0x9c00, n);
        h = UnitActor_FindByUnit(g + 0x1b8 + 0x9c00, x);
        n = 0;
        if (x3 != 0) {
            add(s, o, g, 0, x3);
            n++;
        }
        if (h == 0) break;
        add(s, o, g, n, h);
        break;
    case 4:
        z = UnitActor_FindByUnit(g + 0x1b8 + 0x9c00, Unit_GetByBattleSlot(Efx_GetAttachmentBattleSlot(*(s8 *)(s->f4 + 0x10b))));
        h4 = *(u32 *)(g + 0xc358);
        n = 0;
        goto c4;
    b4:
        if (h4 == z) { h4 = *(u32 *)h4; goto c4; }
        i = 0;
        goto ci4;
    bi4:
        x4 = Unit_GetByBattleSlot(Efx_GetIndexedAttachmentBattleSlot(i));
        if (x4 == 0) {
            i = gEfxCurrentInstance->n;
            goto ei4;
        }
        if (h4 == UnitActor_FindByUnit(g + 0x1b8 + 0x9c00, x4)) goto ei4;
        i++;
    ci4:
        if (i < gEfxCurrentInstance->n) goto bi4;
    ei4:
        if (i < gEfxCurrentInstance->n) { h4 = *(u32 *)h4; goto c4; }
        add(s, o, g, n, h4);
        n++;
        h4 = *(u32 *)h4;
    c4:
        if (h4 == 0) break;
        goto b4;
    case 5:
        n = 0;
        goto c5;
    b5:
        h = UnitActor_FindByUnit(g + 0x1b8 + 0x9c00, Unit_GetByBattleSlot(Efx_GetIndexedAttachmentBattleSlot(n)));
        add(s, o, g, n, h);
        n++;
    c5:
        if (n >= gEfxCurrentInstance->n) break;
        goto b5;
    case 6:
        x = UnitActor_FindByUnit(g + 0x1b8 + 0x9c00, Unit_GetByBattleSlot(Efx_GetAttachmentBattleSlot(*(s8 *)(s->f4 + 0x10b))));
        if (x != 0) {
            add(s, o, g, 0, x);
        }
        n = 1;
        goto c6;
    b6:
        h = UnitActor_FindByUnit(g + 0x1b8 + 0x9c00, Unit_GetByBattleSlot(Efx_GetIndexedAttachmentBattleSlot(n - 1)));
        add(s, o, g, n, h);
        n++;
    c6:
        if (n >= gEfxCurrentInstance->n + 1) break;
        goto b6;
    case 7:
        z7 = UnitActor_FindByUnit(g + 0x1b8 + 0x9c00, Unit_GetByBattleSlot(Efx_GetAttachmentBattleSlot(*(s8 *)(s->f4 + 0x10b))));
        h = *(u32 *)(g + 0xc358);
        n = 0;
        goto c7;
    b7:
        if (h == z7) goto n7;
        add(s, o, g, n, h);
        n++;
    n7:
        h = *(u32 *)h;
    c7:
        if (h == 0) break;
        goto b7;
    case 8:
        z8 = UnitActor_FindByUnit(g + 0x1b8 + 0x9c00, Unit_GetByBattleSlot(Efx_GetIndexedAttachmentBattleSlot(*(s8 *)(s->f4 + 0x10b))));
        h = *(u32 *)(g + 0xc358);
        n = 0;
        goto c8;
    b8:
        if (h == z8) goto n8;
        add(s, o, g, n, h);
        n++;
    n8:
        h = *(u32 *)h;
    c8:
        if (h != 0) goto b8;
        break;
    }
    BattleEffect_UpdateActorPaletteAndTransforms(s);
    return 1;
}
