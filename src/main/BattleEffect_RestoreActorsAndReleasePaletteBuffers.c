#include "types.h"
#pragma opt_lifetimes off
#pragma opt_propagation off
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off

typedef struct F {
    u8 p0[0xfc];
    u8 st;
    u8 fd;
    u8 b0 : 1;
    u8 b1 : 1;
} F;

typedef struct E {
    void *p0;
    u16 *p4;
    void *p8;
    u32 c;
    void *p10;
} E;

typedef struct N {
    struct N *next;
} N;

typedef struct S {
    u8 p0[4];
    u8 *p4;
    u8 pad8[8];
    F *p10;
    u8 pad14[0x21c - 0x14];
    E a[18];
} S;

typedef struct { u8 p[2]; u8 b0 : 1; } D;
typedef struct { u8 p[0x1ef]; u8 n; } Cnt;

typedef struct L {
    void *tgt;
    u16 *bufs[18];
} L;

extern u32 gBattleEffectActorPaletteTransfersEnabled;
extern D gEfxScenePaletteTransitionControlStorage;
extern Cnt *gEfxCurrentInstance;
extern u8 *Battle_GetContext(void);
extern s32 Efx_GetAttachmentBattleSlot(s32);
extern s32 func_02029dd8(s32);
extern s32 Unit_GetByBattleSlot(s32);
extern void *UnitActor_FindByUnit(u8 *, s32);
extern E *BattleEffect_FindActorPaletteRecord(S *, void *);
extern void UnitActor_SetColor(void *, s32);
extern void UnitActor_SetAlpha(void *, s32);
extern void UnitActor_SetRotation(void *, s32);
extern void UnitActor_SetScale(void *, s32, s32);
extern void UnitActor_SetPaletteUpdatesEnabled(void *, s32);
extern u16 *Mem_AllocByCategory(u32, s32);
extern void Mem_FreeAny(void *);
extern void TransferQueue_PushAndFree(s32, void *, void *, u32);

#define BLK_HEAD(e, f) \
    if ((f)->b0 == 1 && (f)->b1 == 0) { \
        UnitActor_SetColor((e)->p0, 0x7fff); \
        UnitActor_SetAlpha((e)->p0, 0x1f); \
        if ((f)->fd == 1) {

#define CAT(a, b) a##b
#define XCAT(a, b) CAT(a, b)
#define COPY(e, d, bound) \
            {   copy_j = 0; \
                goto XCAT(cc, __LINE__); \
            XCAT(cb, __LINE__): \
                d[copy_j] = (e)->p4[copy_j]; \
                copy_j++; \
            XCAT(cc, __LINE__): \
                if (copy_j < (bound) >> 1) goto XCAT(cb, __LINE__); \
            }

#define BLK_SHOW(e, k) \
            if (gBattleEffectActorPaletteTransfersEnabled != 0) { \
                TransferQueue_PushAndFree(1, (e)->p10, ((u16 * volatile *)bufs)[k], (e)->c); \
            } else { \
                Mem_FreeAny(((u16 * volatile *)bufs)[k]); \
            }

#define BLK_TAIL(e, f) \
        } \
    } \
    UnitActor_SetRotation((e)->p0, 0); \
    UnitActor_SetScale((e)->p0, 0x1000, 0x1000); \
    if ((f)->b1 == 0 && gEfxScenePaletteTransitionControlStorage.b0 == 0) { \
        UnitActor_SetPaletteUpdatesEnabled((e)->p0, 1); \
    }

#define OBJ(fn, ex) \
    UnitActor_FindByUnit(g + 0x1b8 + 0x9c00, Unit_GetByBattleSlot(fn(ex)))

#define SEL(self) ((self)->p4[0x10b])

void BattleEffect_RestoreActorsAndReleasePaletteBuffers(S *self)
{
    u8 copy_j;
    F *f;
    u8 *g;
    u16 *d;
    N *it;
    void *tgt;
    u16 *bufs[18];
    void *t2;
    void *o;
    u8 idx;
    E *e;
    u8 i;
    void *t;

    g = Battle_GetContext();
    f = self->p10;
    switch (f->st) {
    case 0:
        i = 0;
        goto c0;
    b0_:
        e = (E *)((u8 *)self + 0x21c + i * 0x14);
        if (e == 0 || e->p0 == 0) goto fin;
        BLK_HEAD(e, f)
            bufs[i] = Mem_AllocByCategory(e->c, 2);
            COPY(e, bufs[i], *(u32 *)((u8 *)self + i * 0x14 + 0x228))
            BLK_SHOW(e, i)
        BLK_TAIL(e, f)
        i++;
    c0:
        if (i < 0x12) goto b0_;
        d = 0;
        goto fin;
    case 1:
        o = OBJ(Efx_GetAttachmentBattleSlot, (s8)SEL(self));
        if (o == 0) goto fin;
        e = BattleEffect_FindActorPaletteRecord(self, o);
        if (e == 0) goto fin;
        BLK_HEAD(e, f)
            bufs[0] = Mem_AllocByCategory(e->c, 2);
            COPY(e, bufs[0], e->c)
            BLK_SHOW(e, 0)
        BLK_TAIL(e, f)
        goto fin;
    case 2:
        o = OBJ(func_02029dd8, (s8)SEL(self));
        if (o == 0) goto fin;
        e = BattleEffect_FindActorPaletteRecord(self, o);
        if (e == 0) goto fin;
        BLK_HEAD(e, f)
            bufs[0] = Mem_AllocByCategory(e->c, 2);
            COPY(e, bufs[0], e->c)
            BLK_SHOW(e, 0)
        BLK_TAIL(e, f)
        goto fin;
    case 3:
        {
            s32 a = Efx_GetAttachmentBattleSlot((s8)SEL(self));
            s32 b = func_02029dd8((s8)SEL(self));
            a = Unit_GetByBattleSlot(a);
            b = Unit_GetByBattleSlot(b);
            t = UnitActor_FindByUnit(g + 0x1b8 + 0x9c00, a);
            t2 = UnitActor_FindByUnit(g + 0x1b8 + 0x9c00, b);
        }
        if (t == 0) goto fin;
        e = BattleEffect_FindActorPaletteRecord(self, t);
        if (e == 0) goto fin;
        BLK_HEAD(e, f)
            bufs[0] = Mem_AllocByCategory(e->c, 2);
            COPY(e, bufs[0], e->c)
            BLK_SHOW(e, 0)
        BLK_TAIL(e, f)
        if (t2 == 0) goto fin;
        e = BattleEffect_FindActorPaletteRecord(self, t2);
        if (e == 0) goto fin;
        BLK_HEAD(e, f)
            bufs[1] = Mem_AllocByCategory(e->c, 2);
            COPY(e, bufs[1], e->c)
            BLK_SHOW(e, 1)
        BLK_TAIL(e, f)
        goto fin;
    case 4:
        tgt = OBJ(Efx_GetAttachmentBattleSlot, (s8)SEL(self));
        it = *(N **)(g + 0xc000 + 0x358);
        idx = 0;
        goto c4;
    b4:
        if (it == tgt) {
            it = it->next;
            goto c4;
        }
        i = 0;
        goto cj;
    bj:
        {
            s32 v = Unit_GetByBattleSlot(func_02029dd8(i));
            if (v == 0) {
                i = gEfxCurrentInstance->n;
                goto xj;
            }
            if (it == UnitActor_FindByUnit(g + 0x1b8 + 0x9c00, v)) goto xj;
            i++;
        }
    cj:
        if (i < gEfxCurrentInstance->n) goto bj;
    xj:
        if (i < gEfxCurrentInstance->n) {
            it = it->next;
            goto c4;
        }
        e = BattleEffect_FindActorPaletteRecord(self, it);
        if (e == 0) goto fin;
        BLK_HEAD(e, f)
            bufs[idx] = Mem_AllocByCategory(e->c, 2);
            COPY(e, bufs[idx], e->c)
            BLK_SHOW(e, idx)
            idx++;
        BLK_TAIL(e, f)
        it = it->next;
    c4:
        if (it != 0) goto b4;
        d = 0;
        goto fin;
    case 5:
        i = 0;
        goto c5;
    b5:
        o = OBJ(func_02029dd8, i);
        if (o == 0) goto fin;
        e = BattleEffect_FindActorPaletteRecord(self, o);
        if (e == 0) goto fin;
        BLK_HEAD(e, f)
            bufs[i] = Mem_AllocByCategory(e->c, 2);
            COPY(e, bufs[i], e->c)
            BLK_SHOW(e, i)
        BLK_TAIL(e, f)
        i++;
    c5:
        if (i < gEfxCurrentInstance->n) goto b5;
        d = 0;
        goto fin;
    case 6:
        o = OBJ(Efx_GetAttachmentBattleSlot, (s8)SEL(self));
        if (o == 0) goto fin;
        e = BattleEffect_FindActorPaletteRecord(self, o);
        if (e == 0) goto fin;
        BLK_HEAD(e, f)
            bufs[0] = Mem_AllocByCategory(e->c, 2);
            COPY(e, bufs[0], e->c)
            BLK_SHOW(e, 0)
        BLK_TAIL(e, f)
        i = 0;
        goto c6;
    b6:
        o = OBJ(func_02029dd8, i);
        if (o == 0) goto fin;
        e = BattleEffect_FindActorPaletteRecord(self, o);
        if (e == 0) goto fin;
        BLK_HEAD(e, f)
            bufs[i + 1] = Mem_AllocByCategory(e->c, 2);
            COPY(e, bufs[i + 1], e->c)
            BLK_SHOW(e, i + 1)
        BLK_TAIL(e, f)
        i++;
    c6:
        if (i < gEfxCurrentInstance->n) goto b6;
        d = 0;
        goto fin;
    case 7:
        t = OBJ(Efx_GetAttachmentBattleSlot, (s8)SEL(self));
        it = *(N **)(g + 0xc000 + 0x358);
        i = 0;
        goto c7;
    b7:
        if (it != t) {
            e = BattleEffect_FindActorPaletteRecord(self, it);
            if (e == 0) goto fin;
            BLK_HEAD(e, f)
                bufs[i] = Mem_AllocByCategory(e->c, 2);
                COPY(e, bufs[i], e->c)
                BLK_SHOW(e, i)
                i++;
            BLK_TAIL(e, f)
        }
        it = it->next;
    c7:
        if (it != 0) goto b7;
        d = 0;
        goto fin;
    case 8:
        t = OBJ(func_02029dd8, (s8)SEL(self));
        it = *(N **)(g + 0xc000 + 0x358);
        i = 0;
        goto c8;
    b8:
        if (it != t) {
            e = BattleEffect_FindActorPaletteRecord(self, it);
            if (e == 0) goto fin;
            BLK_HEAD(e, f)
                bufs[i] = Mem_AllocByCategory(e->c, 2);
                COPY(e, bufs[i], e->c)
                BLK_SHOW(e, i)
                i++;
            BLK_TAIL(e, f)
        }
        it = it->next;
    c8:
        if (it != 0) goto b8;
        goto fin;
    }
fin:
    i = 0;
    e = (E *)((u8 *)self + 0x220);
    it = (N *)((u8 *)self + 0x224);
    goto cleanup_cond;
cleanup_body:
    if (*(u16 **)((u8 *)e + i * 0x14) != 0) {
        Mem_FreeAny(*(u16 **)((u8 *)e + i * 0x14));
        *(u16 **)((u8 *)e + i * 0x14) = 0;
    }
    if (*(void **)((u8 *)it + i * 0x14) != 0) {
        void **pp = (void **)((u8 *)it + i * 0x14);
        Mem_FreeAny(*(void **)((u8 *)it + i * 0x14));
        *pp = 0;
    }
    i++;
cleanup_cond:
    if (i < 0x12) goto cleanup_body;
}
