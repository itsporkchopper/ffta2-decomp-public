#include "types.h"
#pragma opt_propagation off


typedef struct {
    u8 b0;
    u8 b1;
    u16 w2;
    u32 f4;
    u32 f8;
    u8 pad[0x30 - 0xc];
    u8 b30;
} E;

typedef struct {
    u8 pad0[8];
    u8 b8;
    u8 pad1[3];
    u32 fc;
    u8 b10[0x1a4];
    u8 pad2[0x1c];
    u32 p1d0;
    u8 pad3[0x1ec - 0x1d4];
    u8 b1ec;
    u8 pad4[2];
    u8 b1ef;
    u8 pad5;
    u8 b1f1;
    u16 lo1f2 : 9;
    u16 bit9 : 1;
    u16 hi1f2 : 6;
    u8 pad6[0x204 - 0x1f4];
    void (*fn204)(u32, u32, u32, u32);
    u32 p208;
    void (*fn20c)(u32, u32, u32, u32);
    u32 p210;
    u8 pad7[0x21c - 0x214];
    u8 b21c;
    u8 b21d;
    u8 pad8[0x228 - 0x21e];
    u32 lo228 : 8;
    u32 bit8 : 1;
    u32 hi228 : 23;
} A;

typedef struct { u8 pad[0xc]; s8 cur; } B;
typedef struct { u8 pad[0x60]; struct { u8 pad[0x26]; s16 h26; u8 pad2[2]; s16 h2a; } *f60; u8 pad2[0xc]; s32 f70; } C3;
typedef struct { u8 pad[0xa0]; u8 lo : 4; u8 bit4 : 1; u8 hi : 3; } G76;
typedef struct {
    u16 h0;
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2rest : 6;
    u8 pad[0x3ac - 3];
    u32 f3ac, f3b0, f3b4, f3b8, f3bc, f3c0;
    u8 pad2[0x3cc - 0x3c4];
    u32 f3cc, f3d0, f3d4, f3d8, f3dc, f3e0;
    u8 pad3[0x3ec - 0x3e4];
    u32 f3ec, f3f0, f3f4, f3f8, f3fc, f400;
    u8 pad4[0x41c - 0x404];
    u32 f41c, f420;
} G40;
typedef struct { u32 x, y, z; } V3;
typedef struct Nd { struct Nd *next; u8 pad[0x56]; u8 b5a; } Nd;

extern A *gEfxCurrentInstance;
extern B *gEfxCurrentCommandContext;
extern u32 gEfxCurrentSequenceContext;
extern u32 gEfxCurrentResourceGroup;
extern u32 data_02128f1c, gEfxCurrentSequenceResourceTable, gEfxCurrentTransformResourceTableSlot, gEfxCurrentNodeResourceTableSlot, gEfxCurrentElementResourceTableSlot;
extern u32 gEfxCurrentTransformList, gEfxCurrentSequenceSlots, gEfxCurrentNodeContext;
extern struct { u32 a; u8 b; } data_02128f24;
extern u8 data_02128308[];
extern G76 data_0212876c;
extern G40 data_02128340;
typedef u32 Row8[8];
extern Row8 data_02128344[], data_02128348[], data_0212834c[], data_02128350[];
extern Row8 data_02128354[], data_02128358[], data_0212835c[], data_02128360[];
extern u8 gEfxFirstActorPaletteTransitionByteCount[], data_02128588[], data_0212858c[], data_02128590[], data_02128594[];

extern void EfxNode_ReleaseExceptSerial(s32);
extern void EfxTransform_ReleaseExceptCurrentAndKey(s32);
extern void Efx_CopyInstanceStateToContext(A *);
extern u32 Battle_GetUnitBySlotIndex(u32);
extern void EventScript_SetEffectSignaledUnit(u32);
extern void EfxAudio_PlaySoundEvent(u32, E *, s32, s32, s32);
extern void EfxSequence_ReleaseCommandsExceptEntry(u32, u32);
extern void Map_ResumeAllTextureAnimations(void);
extern void Map_PauseAllTextureAnimations(void);
extern u32 EfxCommon_CreateInstance(u32, u32, u32, u32);
extern void EfxCommon_StartSequence(u32, u32);
extern s32 Efx_GetSceneRuntimeState(void);
extern void Efx_SetSceneRuntimeState(s32);
extern void EfxSequence_RequestReleaseOtherCommands(u32, u32, u32);
extern void Graphics_FadeToWhite(s32, s32);
extern void Graphics_FadeToBlack(s32, s32);
extern void EfxAudio_ReleaseArchive(void *, void *, s32);
extern u8 *Battle_GetContext(void);
extern void UnitActor_SetColor(void *a, s32 b);
extern void UnitActor_SetAlpha(void *a, u8 b);
extern u32 UnitActor_GetPaletteData(void *p, void *node, void *o);
extern u32 UnitActor_GetPaletteAddress(void *node);
extern void TransferQueue_Push(u32, u32, u32, u32);
extern void UnitActor_SetPaletteUpdatesEnabled(void *, u32);
extern void Map_SetLayerColor(s32 a, s32 b);
extern void Map_SetLayerColorIntensity(s32 a, s32 b);
extern void Map_SetLayerColorMode(s32 a, s32 b);
extern void Map_SetEnvironmentLayerAlpha(s32 a, s32 b);
extern u16 UnitActor_GetColor(void *);
extern void *Mem_AllocByCategory(u32, u32);
extern u32 PaletteHeap_GetMappedAddress(u32 id);
extern u16 Map_GetLayerColor(s32 a);
extern u8 Map_GetEnvironmentLayerAlpha(s32 a);
extern s32 Efx_GetAttachmentBattleSlot(s32);
extern s32 Unit_GetByBattleSlot(s32);
extern u8 *UnitActor_FindByUnit(u8 *, u32);
extern void UnitActor_GetEffectiveTilePosition(u8 *h, u8 *a, u8 *b);
extern void Map_ProjectTileSurfacePosition(s16 *a, s16 *b, s16 *c, u32 tx, u32 ty);
extern s32 func_02029dd8(s32);
extern void MapCursor_GetTilePosition(s16 *a, s16 *b, s16 *c);
extern void UnitActor_GetEffectAttachmentPosition(s32 a, s16 *v);
extern void Battle_StartFourPointCameraMove(s32 a, s32 b, s32 c);

static inline void setctx(A *a)
{
    u32 p = a->p1d0;
    gEfxCurrentResourceGroup = p;
    gEfxCurrentInstance = a;
    data_02128f1c = p + 0x10;
    gEfxCurrentSequenceResourceTable = p + 0x1c;
    gEfxCurrentTransformResourceTableSlot = p + 0x220;
    gEfxCurrentNodeResourceTableSlot = p + 0x224;
    gEfxCurrentElementResourceTableSlot = p + 0x228;
    gEfxCurrentTransformList = (u32)a + 0x38;
    gEfxCurrentSequenceSlots = (u32)a + 0x40;
    gEfxCurrentNodeContext = (u32)a + 0x88;
    Efx_CopyInstanceStateToContext(a);
}

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_loop_invariants off
s32 EfxCommand_ExecuteTimedEvents(u8 *self, s32 a1, s32 a2, s32 a3)
{
    u32 tmp;
    s32 cursor;
    u16 *tmp2;
    struct { s16 x, y, z; } s50;
    s16 s4e;
    s16 s4c;
    s16 s4a;
    s16 s48;
    s16 s46;
    s16 s44;
    s32 i;
    s32 fx;
    Nd *nd;
    u32 idx;
    E *e;
    u32 x;
    u32 sd;
    u32 sc;
    B *b;
    A *a;
    void (*f)(u32, u32, u32, u32);
    s32 k;
    if (self[0x10] == 0) return 1;
    fx = a3 >> 12;
    i = 0;
    goto cond;
body:
    e = (E *)(self + 0x14 + i * 0x34);
    if (e->w2 > fx) goto end;
    if (e->w2 < fx - 1) goto next;
    if (e->b30 == 1) {
        if (gEfxCurrentCommandContext->cur != gEfxCurrentInstance->b1ef - 1) goto next;
    }
    switch (e->b0) {
    case 0x2a:
        EfxNode_ReleaseExceptSerial(-1);
        EfxTransform_ReleaseExceptCurrentAndKey(a1);
        break;
    case 3: {
        s32 n;
        b = gEfxCurrentCommandContext;
        k = b->cur;
        if (k == -1) k = 0;
        a = gEfxCurrentInstance;
        n = a->b1ef;
        if (k >= n) break;
        if (a->bit8 == 1) break;
        if (a->bit9 == 0) {
            x = a->b10[k];
            sc = gEfxCurrentSequenceContext;
            sd = gEfxCurrentResourceGroup;
            f = a->fn204;
            if (f != 0) {
                if (n == 1 || k == n - 1) {
                    f((*(A *volatile *)&gEfxCurrentInstance)->p208, x, 0, n - 1);
                } else if (data_02128f24.a != 0) {
                    data_02128f24.a = 0;
                    {
                        u32 bb = data_02128f24.b;
                        x = a->b10[0];
                        /* ROM forwards r5, also used by the later palette and target loops. */
                        a->fn204(a->p208, x, bb, cursor);
                    }
                } else {
                    f(a->p208, x, (&a->b10[k])[1], k);
                }
            }
            gEfxCurrentInstance = a;
            gEfxCurrentResourceGroup = sd;
            setctx(a);
            gEfxCurrentCommandContext = b;
            gEfxCurrentSequenceContext = sc;
            gEfxCurrentInstance->b1f1++;
            EventScript_SetEffectSignaledUnit(Battle_GetUnitBySlotIndex(x));
        } else {
            if (data_0212876c.bit4) a->fc |= 1 << k;
            gEfxCurrentInstance->b1f1++;
        }
        break;
    }
    case 4: {
        b = gEfxCurrentCommandContext;
        k = b->cur;
        if (k == -1) k = 0;
        a = gEfxCurrentInstance;
        if (a->bit9 == 0) {
            x = a->b8;
            sc = gEfxCurrentSequenceContext;
            sd = gEfxCurrentResourceGroup;
            f = a->fn20c;
            if (f != 0) f(a->p210, x, 0, 0);
            gEfxCurrentInstance = a;
            gEfxCurrentResourceGroup = sd;
            setctx(a);
            gEfxCurrentCommandContext = b;
            gEfxCurrentSequenceContext = sc;
            gEfxCurrentInstance->b1f1++;
            EventScript_SetEffectSignaledUnit(Battle_GetUnitBySlotIndex(x));
        } else {
            if (data_0212876c.bit4) a->fc |= 1 << k;
            gEfxCurrentInstance->b1f1++;
        }
        break;
    }
    case 5:
    case 0x27:
        EfxAudio_PlaySoundEvent(0, e, a1, a2, a3);
        break;
    case 6: {
        s32 y, x, z, w;
        u8 *p, *q, *r;
        x = 0;
        goto c6a;
b6a:
        p = (((u8 **)gEfxCurrentSequenceResourceTable) + x)[1];
        if (p == 0) goto n6a;
        y = 0;
        goto c6b;
b6b:
        q = (((u8 **)p) + y)[0xb];
        if (q == 0) goto n6b;
        z = 0;
        goto c6c;
b6c:
        r = (((u8 **)q) + z)[5];
        if (r == 0) goto n6c;
        if (r[1] != 2) goto n6c;
        w = 0;
        goto c6d;
b6d:
        {
            u8 *s = r + 0x14 + w * 0x34;
            if (s[0] == 5 && *(u32 *)(s + 0x2c) != 0 && s[0x2a] != 0) {
                EfxAudio_ReleaseArchive(s + 0x2c, s + 0x12, 1);
            }
        }
        w++;
c6d:
        if (w < r[0x10]) goto b6d;
n6c:
        z++;
c6c:
        if (z < q[3]) goto b6c;
n6b:
        y++;
c6b:
        if (y < 0x10) goto b6b;
n6a:
        x++;
c6a:
        if (x < 0x80) goto b6a;
        break;
    }
    case 8:
        EfxSequence_ReleaseCommandsExceptEntry(gEfxCurrentSequenceContext, (u32)gEfxCurrentCommandContext);
        EfxTransform_ReleaseExceptCurrentAndKey(a1);
        gEfxCurrentInstance->b1ec &= ~4;
        break;
    case 10:
        Map_ResumeAllTextureAnimations();
        break;
    case 11:
        Map_PauseAllTextureAnimations();
        break;
    case 13:
        EfxCommon_StartSequence(EfxCommon_CreateInstance(gEfxCurrentInstance->b8, (u32)gEfxCurrentInstance + 0x10, gEfxCurrentInstance->b1ef, e->f4), e->f8);
        break;
    case 22:
        if (Efx_GetSceneRuntimeState() == 1) Efx_SetSceneRuntimeState(2);
        if (data_02128308[0] == 0 && (s8)data_02128308[0x34] == 1) data_02128308[0] = 2;
        break;
    case 21:
        if (Efx_GetSceneRuntimeState() == 1) Efx_SetSceneRuntimeState(2);
        if (e->f4 == 0) {
            u8 *g = Battle_GetContext();
            Nd *nd = *(Nd **)(g + 0xc358);
            goto c21a;
b21a:
            {
                u32 m;
                UnitActor_SetColor(nd, 0x7fff);
                UnitActor_SetAlpha(nd, 0x1f);
                m = UnitActor_GetPaletteData(g + 0x1b8 + 0x9c00, nd, &tmp);
                TransferQueue_Push(1, UnitActor_GetPaletteAddress(nd), tmp, m);
                UnitActor_SetPaletteUpdatesEnabled(nd, 1);
                nd = nd->next;
            }
c21a:
            if (nd != 0) goto b21a;
            Map_SetLayerColor(0, 0x7fff);
            Map_SetLayerColorIntensity(0, 0x1f);
            Map_SetLayerColorMode(0, 0);
            Map_SetLayerColor(2, 0x7fff);
            Map_SetLayerColorIntensity(2, 0x1f);
            Map_SetLayerColorMode(2, 0);
            Map_SetLayerColor(1, 0x7fff);
            Map_SetEnvironmentLayerAlpha(1, 0x1f);
            Map_SetLayerColorIntensity(1, 0x1f);
            Map_SetLayerColorMode(1, 0);
        } else {
            u8 *g;
            if (data_02128340.b0) break;
            g = Battle_GetContext();
            nd = *(Nd **)(g + 0xc358);
            idx = 0;
            goto c21b;
b21b:
            {
                u16 c = UnitActor_GetColor(nd);
                s32 cr = c & 0x1f;
                s32 cg = ((c & 0x3e0) >> 5) & 0xff;
                s32 cb = ((c & 0x7c00) >> 10) & 0xff;
                s32 ca = nd->b5a;
                data_02128348[idx][0] = cr << 12;
                data_02128350[idx][0] = cg << 12;
                data_02128358[idx][0] = cb << 12;
                data_02128360[idx][0] = ca << 12;
                data_02128344[idx][0] = ((0x1f - cr) << 12) / e->f4;
                data_0212834c[idx][0] = ((0x1f - cg) << 12) / e->f4;
                data_02128354[idx][0] = ((0x1f - cb) << 12) / e->f4;
                data_0212835c[idx][0] = ((0x1fU - ca) << 12) / e->f4;
                UnitActor_SetPaletteUpdatesEnabled(nd, 0);
                *(u32 *)(gEfxFirstActorPaletteTransitionByteCount + idx * 0x14) = UnitActor_GetPaletteData(g + 0x1b8 + 0x9c00, nd, &tmp2);
                *(void **)(data_02128588 + idx * 0x14) = Mem_AllocByCategory((*(u32 *)(gEfxFirstActorPaletteTransitionByteCount + idx * 0x14) * 0xc) >> 1, 2);
                *(void **)(data_0212858c + idx * 0x14) = Mem_AllocByCategory((*(u32 *)(gEfxFirstActorPaletteTransitionByteCount + idx * 0x14) * 0xc) >> 1, 2);
                *(void **)(data_02128590 + idx * 0x14) = Mem_AllocByCategory(*(u32 *)(gEfxFirstActorPaletteTransitionByteCount + idx * 0x14), 2);
                data_02128594[idx * 0x14] = 0;
                TransferQueue_Push(0x24, *(u32 *)(data_02128590 + idx * 0x14), PaletteHeap_GetMappedAddress(UnitActor_GetPaletteAddress(nd)), *(u32 *)(gEfxFirstActorPaletteTransitionByteCount + idx * 0x14));
                cursor = 0;
                goto c21c;
b21c:
                {
                    u16 h = tmp2[cursor];
                    u8 hr = h & 0x1f;
                    u8 hg = (h & 0x3e0) >> 5;
                    u8 hb = (h & 0x7c00) >> 10;
                    ((V3 *)*(u8 **)(data_0212858c + (u32)idx * 0x14))[cursor].x = hr << 12;
                    ((V3 *)*(u8 **)(data_0212858c + (u32)idx * 0x14))[cursor].y = hg << 12;
                    ((V3 *)*(u8 **)(data_0212858c + (u32)idx * 0x14))[cursor].z = hb << 12;
                    cursor++;
                }
c21c:
                if ((u32)cursor < *(u32 *)(gEfxFirstActorPaletteTransitionByteCount + idx * 0x14) >> 1) goto b21c;
                nd = nd->next;
                idx = (u8)(idx + 1);
            }
c21b:
            if (nd != 0) goto b21b;
            {
                u16 c = Map_GetLayerColor(0);
                u8 cr = c & 0x1f;
                u8 cg = (c & 0x3e0) >> 5;
                u8 cb = (c & 0x7c00) >> 10;
                data_02128340.f3b0 = cr << 12;
                data_02128340.f3d0 = cg << 12;
                data_02128340.f3f0 = cb << 12;
                data_02128340.f3ac = ((0x1f - cr) << 12) / e->f4;
                data_02128340.f3cc = ((0x1f - cg) << 12) / e->f4;
                data_02128340.f3ec = ((0x1f - cb) << 12) / e->f4;
            }
            {
                u16 c = Map_GetLayerColor(2);
                u8 cr = c & 0x1f;
                u8 cg = (c & 0x3e0) >> 5;
                u8 cb = (c & 0x7c00) >> 10;
                data_02128340.f3b8 = cr << 12;
                data_02128340.f3d8 = cg << 12;
                data_02128340.f3f8 = cb << 12;
                data_02128340.f3b4 = ((0x1f - cr) << 12) / e->f4;
                data_02128340.f3d4 = ((0x1f - cg) << 12) / e->f4;
                data_02128340.f3f4 = ((0x1f - cb) << 12) / e->f4;
            }
            {
                u16 c = Map_GetLayerColor(1);
                u8 cr = c & 0x1f;
                u8 cg = (c & 0x3e0) >> 5;
                u8 cb = (c & 0x7c00) >> 10;
                u8 ca = Map_GetEnvironmentLayerAlpha(1);
                data_02128340.f3c0 = cr << 12;
                data_02128340.f3e0 = cg << 12;
                data_02128340.f400 = cb << 12;
                data_02128340.f420 = ca << 12;
                data_02128340.f3bc = ((0x1f - cr) << 12) / e->f4;
                data_02128340.f3dc = ((0x1f - cg) << 12) / e->f4;
                data_02128340.f3fc = ((0x1f - cb) << 12) / e->f4;
                data_02128340.f41c = ((0x1fU - ca) << 12) / e->f4;
            }
            Map_SetLayerColorIntensity(0, 0x1f);
            Map_SetLayerColorMode(0, 0);
            Map_SetLayerColorIntensity(2, 0x1f);
            Map_SetLayerColorMode(2, 0);
            Map_SetLayerColorIntensity(1, 0x1f);
            Map_SetLayerColorMode(1, 0);
            data_02128340.b0 = 1;
            data_02128340.b1 = 1;
            data_02128340.h0 = e->f4;
        }
        break;
    case 0x29:
        EfxSequence_RequestReleaseOtherCommands(gEfxCurrentSequenceContext, (u32)gEfxCurrentCommandContext, e->f4);
        break;
    case 0x2b: {
        u8 *g = Battle_GetContext();
        s32 v = e->f4;
        if (v == 0) v = 1;
        switch (*(u8 *)&e->f8) {
        case 1: {
            u8 *h = UnitActor_FindByUnit(g + 0x1b8 + 0x9c00, Unit_GetByBattleSlot(Efx_GetAttachmentBattleSlot(gEfxCurrentCommandContext->cur)));
            if (h == 0) break;
            UnitActor_GetEffectiveTilePosition(h, (u8 *)&s4e, (u8 *)&s4c);
            Map_ProjectTileSurfacePosition(&s4a, &s48, &s46, (u8)s4e, (u8)s4c);
            goto show;
        }
        case 2: {
            u8 *h = UnitActor_FindByUnit(g + 0x1b8 + 0x9c00, Unit_GetByBattleSlot(func_02029dd8(gEfxCurrentCommandContext->cur)));
            if (h == 0) break;
            UnitActor_GetEffectiveTilePosition(h, (u8 *)&s4e, (u8 *)&s4c);
            Map_ProjectTileSurfacePosition(&s4a, &s48, &s46, (u8)s4e, (u8)s4c);
            goto show;
        }
        case 4: {
            u8 cnt = 0;
            s32 minx;
            s32 maxx;
            s32 miny;
            s32 maxy;
            s32 maxz;
            cursor = 0;
            goto c2b;
b2b:
            {
                s32 hh = Unit_GetByBattleSlot(func_02029dd8(cursor));
                u8 *h;
                if (hh == 0) goto n2b;
                h = UnitActor_FindByUnit(g + 0x1b8 + 0x9c00, hh);
                if (h == 0) goto n2b;
                UnitActor_GetEffectiveTilePosition(h, (u8 *)&s4e, (u8 *)&s4c);
                Map_ProjectTileSurfacePosition(&s4a, &s48, &s46, (u8)s4e, (u8)s4c);
                if (cnt++ == 0) {
                    maxx = s4a;
                    maxy = s48;
                    maxz = s46;
                    minx = maxx;
                    miny = maxy;
                } else {
                    if (s4a < minx) minx = s4a;
                    else if (s4a > maxx) maxx = s4a;
                    if (s48 < miny) miny = s48;
                    else if (s48 > maxy) maxy = s48;
                    if (s46 > maxz) maxz = s46;
                }
            }
n2b:
            cursor++;
c2b:
            if ((s32)cursor < gEfxCurrentInstance->b1ef) goto b2b;
            s4a = minx + (maxx - minx) / 2;
            s48 = miny + (maxy - miny) / 2;
            s46 = maxz;
            goto show;
        }
        case 5:
            s4e = gEfxCurrentInstance->b21c;
            s4c = gEfxCurrentInstance->b21d;
            if (s4e == 0xff) MapCursor_GetTilePosition(&s4e, &s44, &s4c);
            Map_ProjectTileSurfacePosition(&s4a, &s48, &s46, (u8)s4e, (u8)s4c);
            goto show;
        case 6:
            UnitActor_GetEffectAttachmentPosition(Unit_GetByBattleSlot(Efx_GetAttachmentBattleSlot(gEfxCurrentCommandContext->cur)), (s16 *)&s50);
            s4a = s50.x;
            s48 = s50.y + 0xc;
        case 3:
        show:
            Battle_StartFourPointCameraMove(s4a - 0x80, s48 - 0x78, v);
            break;
        }
        break;
    }
    case 26: {
        C3 *p = (C3 *)gEfxCurrentSequenceContext;
        s32 m = p->f70;
        u32 base = (gEfxCurrentInstance->b1ef - 1) * (u32)m;
        s32 h = p->f60->h26;
        u32 sum = h + base;
        if (h > 0 && m > 0) {
            if (sum <= e->f4) {
                p->f60->h26 = e->f4 - base;
                p = (C3 *)gEfxCurrentSequenceContext;
                p->f60->h2a = (u32)p->f60->h26 + (u32)p->f70;
            }
        }
        break;
    }
    case 28:
        Graphics_FadeToWhite(3, (u16)e->f4);
        break;
    case 29:
        Graphics_FadeToBlack(3, (u16)e->f4);
        break;
    }
next:
    i++;
cond:
    if (i < self[0x10]) goto body;
end:
    return 1;
}
