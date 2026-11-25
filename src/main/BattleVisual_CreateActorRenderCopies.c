#include "types.h"

typedef struct { u8 pad[0x10]; u32 f10; u32 f14; } E;
typedef struct { u8 pad[0x10]; u8 f10[0x14]; s16 h24; s16 h26; s16 h28; u8 pad2[0x3a]; u16 h64; u16 h66; u16 h68; u8 pad3[2]; u32 f6c; u8 b70; } Q;
typedef struct { u16 a, b, c; } V3s;
typedef struct { void *f0; u8 pad[0x10]; u8 *f14; } O;
typedef struct { u8 pad[0x38]; u32 f38; } Z;

extern void Unit_GetTilePosition(u32 a, u8 *b, u8 *c);
extern E *func_0207b998(Z *z);
extern E *func_0207b9a0(Z *z, E *e);
extern u32 UnitActor_FindByUnit(void *a, u32 b);
extern void func_0205b654(void *a, u32 b);
extern Q *Mem_AllocHeap5Tail(u32 n);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern void UnitActor_CopyRenderInstanceByUnit(u32 a, void *b);
extern void UnitActor_GetWorldPositionByUnit(u32 a, u16 *b, u16 *c, u16 *d);
extern u8 Unit_GetDirection(u32 a);
extern void UnitActor_SetPositionSourceByUnit(u32 a, void *b);
extern u32 Dir_FromDelta(s32 a, s32 b);
extern void Dir_GetDelta(u32 a, s8 *b, s8 *c);
extern void *List_Append(void *a, void *b);

void BattleVisual_CreateActorRenderCopies(O *o, Z *z) {
    u8 b[4];
    s8 s[2];
    E *e;
    Q *q;
    u32 r;
    void *r2;
    if (z->f38 == 0) return;
    Unit_GetTilePosition(z->f38, &b[3], &b[2]);
    e = func_0207b998(z);
    goto cond;
body:
    if (e->f14 != 0) {
        func_0205b654(o->f14 + 0x1b8 + 0x9c00, UnitActor_FindByUnit(o->f14 + 0x1b8 + 0x9c00, e->f10));
        q = Mem_AllocHeap5Tail(0x74);
        MI_CpuFill8(q, 0, 0x74);
        UnitActor_CopyRenderInstanceByUnit(e->f14, q->f10);
        *(V3s *)&q->h64 = *(V3s *)&q->h24;
        UnitActor_GetWorldPositionByUnit(e->f10, &q->h64, &q->h66, &q->h68);
        q->b70 = Unit_GetDirection(e->f10);
        q->f6c = e->f10;
        UnitActor_SetPositionSourceByUnit(e->f10, q->f10);
        Unit_GetTilePosition(e->f14, &b[1], &b[0]);
        r = Dir_FromDelta((s16)(b[3] - b[1]), (s16)(b[3] - b[0]));
        Dir_GetDelta(r, &s[1], &s[0]);
        q->h24 += s[1] << 3;
        q->h28 += s[0] << 3;
        o->f0 = List_Append(o->f0, q);
    }
    e = func_0207b9a0(z, e);
cond:
    if (e != 0) goto body;
}
