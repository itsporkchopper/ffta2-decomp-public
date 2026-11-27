#include "types.h"
extern void *UnitActor_FindByUnit(void *a);
extern void *UnitActor_FindFree(void *a);
extern u32 Rand_NextU32(s32 z);
extern void UnitActor_SetColor(void *n, s32 v);
extern void UnitActor_SetAlpha(void *n, s32 v);
extern void SpriteInstance_Init(void *p);
extern u32 Unit_GetProperty(u32 id, s32 n);
extern s32 UnitActor_ChoosePolygonId(void *a);
extern void UnitActor_SetTileVertexColorUpdatesEnabled(void *n, s32 f);
extern s32 func_02065d94(u32 id);
extern void *Mem_AllocHeap6(s32 n);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern void SpriteInstance_InitForProjection(void *p);
extern void UnitActor_SyncTilePlacement(void *n);
extern void *List_Prepend(void *l, void *n);
extern void UnitActor_QueueAnimation(void *a, void *n, u32 c, u32 d, u32 e, u32 f, u32 g);
extern void UnitActor_QueueStateAnimation(void *a, void *n, s32 z);
extern void *UnitActor_EnqueueCommand(void *a, void *n);
extern void UnitActor_AddStatusIconEntry(u32 id);

static inline BOOL fl(u32 id) { return (Unit_GetProperty(id, 8) & 0x20) != 0; }
static inline BOOL lt(u32 c) { return c < 0xff; }
typedef struct N {
    u8 p0[0xc]; u32 fc; u32 f10; u32 f14; u32 f18; u8 f1c[0xc]; u8 p1[0x28 - 0x28 + 0]; 
} N;
typedef struct { u8 p[0xc]; u32 fc; u32 f10; u32 f14; u32 f18; u8 f1c[0x0c]; void *f28; u8 q[0x64 - 0x2c]; u32 f64; u8 r[0xef - 0x68]; u8 fef; } M;
typedef struct { u8 q[0x48]; u32 f48; u8 r[0x54 - 0x4c]; } E;
typedef struct { u8 q[0x5a0]; void *f5a0; u32 f5a4; void *f5a8; E *f5ac; void *f5b0; } S;
typedef struct { u8 p[0x2000]; S s; } A;
typedef struct { u8 p[0x10]; u8 f10; u8 f11; u16 f12; } O;

#pragma opt_strength_reduction off
void *UnitActor_GetOrCreate(A *a, u32 id, u32 c, u32 d, u32 e)
{
    M *n;
    s32 v;
    u32 base;
    s32 i;
    void *t = UnitActor_FindByUnit(a);
    if (t != 0) return t;
    n = UnitActor_FindFree(a);
    base = *(u32 *)0x027ffc3c;
    n->f10 = base + Rand_NextU32(0);
    n->f14 = 0x5d588b65;
    n->f18 = 0x269ec3;
    UnitActor_SetColor(n, 0x7fff);
    UnitActor_SetAlpha(n, 0x1f);
    n->fc = id;
    SpriteInstance_Init(n->f1c);
    if (fl(id)) v = 5; else v = UnitActor_ChoosePolygonId(a);
    n->f64 = v;
    n->f28 = n->f1c;
    UnitActor_SetTileVertexColorUpdatesEnabled(n, 1);
    n->fef = 0x1f;
    if (func_02065d94(id) != 0) {
        if (a->s.f5ac == 0) {
            a->s.f5ac = Mem_AllocHeap6(0x1a4);
            MI_CpuFill8(a->s.f5ac, 0, 0x1a4);
            i = 0;
            goto cond;
body:
            SpriteInstance_InitForProjection((u8 *)a->s.f5ac + i * 0x54);
            *(void **)((u8 *)a->s.f5ac + i * 0x54 + 0xc) = (u8 *)a->s.f5ac + i * 0x54;
            *(s32 *)((u8 *)a->s.f5ac + i * 0x54 + 0x48) = UnitActor_ChoosePolygonId(a);
            i++;
cond:
            if (i < 5) goto body;
        }
        a->s.f5b0 = Mem_AllocHeap6(0x14);
        MI_CpuFill8(a->s.f5b0, 0, 0x14);
        a->s.f5a8 = n;
    }
    UnitActor_SyncTilePlacement(n);
    a->s.f5a0 = List_Prepend(a->s.f5a0, n);
    switch (c < 0xff) {
    default:
        UnitActor_QueueAnimation(a, n, c, d, e, 0, 0);
        break;
    case 0:
        UnitActor_QueueStateAnimation(a, n, 0);
        {
            O *o = UnitActor_EnqueueCommand(a, n);
            o->f10 = 0xc;
            o->f12 = 0x101;
        }
        break;
    }
    UnitActor_AddStatusIconEntry(id);
    return n;
}
