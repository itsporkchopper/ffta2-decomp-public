#include "types.h"
typedef struct { u32 a : 4; u32 b : 4; u32 c : 4; u32 d : 4; } W;
typedef struct { u32 f0, f4, f8; void (*fc)(u32); } D;
typedef struct { u32 f0, f4; } A;
typedef struct {
    u8 f0; u8 pad[3]; u8 *f4; u32 f8; u32 fc; void *f10; A *f14; void *f18; A *f1c;
    u8 f20; u8 f21; u8 pad2[2]; u8 f24[12];
} T;
extern s32 Unit_GetProperty(u32, s32);
extern W *BattleMapObject_GetTileData(u32);
extern void func_020fa7c8(u8);
extern u32 func_02022f10(void);
extern u32 func_020242f0(u32, u32);
extern void func_020496cc(u32, D *);
extern void MI_CpuFill8(void *, u32, u32);
extern void func_020fafb8(void);
extern u32 Unit_GetDirection(u32);
extern void func_020250a8(void *, u32);
extern void func_0202443c(void *);
extern s32 func_020496a4(u32);
extern u8 *Battle_GetContext(void);
extern s32 UnitActor_AreAllQueuesEmpty(void *);
extern s32 UnitActor_IsQueueEmptyByUnit(void *, u32);
extern s32 func_0206ef30(void);
void func_020fb060(A *a, u32 b, u32 c, D *d)
{
    u8 loc;
    T t;
    u32 r4;
    s32 v;
    loc = Unit_GetProperty(a->f0, 2);
    func_020fa7c8(BattleMapObject_GetTileData(a->f4)->c);
    r4 = func_020242f0(func_02022f10(), 1);
    func_020496cc(r4, d);
    MI_CpuFill8(&t, 0, 0x30);
    t.f0 = loc;
    t.f4 = &loc;
    t.f8 = 1;
    t.f20 = b;
    t.f10 = (void *)func_020fafb8;
    t.fc = r4;
    t.f14 = a;
    t.f21 = c;
    t.f18 = (void *)func_020fafb8;
    t.f1c = a;
    func_020250a8(t.f24, Unit_GetDirection(a->f0));
    func_0202443c(&t);
loop:
    d->fc(1);
    if (func_020496a4(r4) == 0) goto loop;
    if (Battle_GetContext() == 0) v = 1;
    else v = UnitActor_AreAllQueuesEmpty(Battle_GetContext() + 0x1b8 + 0x9c00);
    if (v == 0) goto loop;
loop2:
    d->fc(1);
    if (UnitActor_IsQueueEmptyByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, a->f0) == 0) goto loop2;
    if (func_0206ef30() == 0) goto loop2;
}
