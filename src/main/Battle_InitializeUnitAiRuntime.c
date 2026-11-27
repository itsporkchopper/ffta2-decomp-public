#include "types.h"
typedef struct { u8 pad[0xc93c]; s8 f; } B;
typedef struct { u8 pad[0xc]; s32 (*fn)(s32); } O;
typedef struct { u8 pad[0xc0]; s32 fc0; } R;
typedef struct { s32 f0; u8 f4, f5; u16 f6; u8 f8, f9; u8 pad[2]; s32 fc, f10, f14, f18, f1c, f20; u8 pad2[0x7e - 0x24]; u16 f7e; u8 pad3[0x11008 - 0x80]; u32 fl; u8 e[1]; } T;
typedef struct { u32 pad[2]; u32 fl; } W;
typedef struct { u8 b0, b1, b2, b3; } E;
typedef struct { T *p; T *q; } P;
extern P gBattleCurrentUnitAiRuntime;
extern const char gBattleUnitAiProgramPathFormatStorage[];
extern B *Battle_GetContext(void);
extern void BattleCalc_AcquireRuntime(void *);
extern s32 BattleCalc_IsRuntimeReady(void *);
extern R *UnitActor_FindByUnit(void *, s32);
extern void Map_GetTileDimensions(u8 *, u8 *);
extern s32 Battle_AllocateTileSearchRequest(s32, s32);
extern void Battle_InitializeTileSearchRequestFromUnit(s32, s32);
extern void Battle_EnqueueTileSearchRequest(s32);
extern s32 Battle_IsTileSearchRequestQueued(s32);
extern T *Mem_AllocHeap5(s32);
extern void MI_CpuFill8(void *, s32, s32);
extern s32 Unit_GetBattleSlotProperty(s32, s32);
extern s32 Rand_NextU32(s32);
extern s32 Unit_TestFlag(s32, s32);
extern s32 Unit_TestFlagSafe(s32, s32);
extern s32 Battle_HasFilteredUnitWithTable20Record204Flag(T *);
extern s32 UnitList_CollectUnits(s32, s32, s32 *, s32);
extern s32 Unit_GetProperty(s32, s32);
extern s32 func_02062228(s32, s32);
extern s32 Battle_ResolveUnitAiProgramIndex(s32);
extern s32 FileEntry_LoadFormattedBlocking(O *, const char *, s32, void *);
extern s32 ScriptVm_GetContextSizeForProgram(s32, s32);
extern s32 Mem_AllocHeap6OrHeap5Tail(s32);
extern s32 Mem_AllocFromHeap(s32, s32, s32, s32);
extern void Battle_ResetActionCommands(void *);
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
static inline s32 chk(s32 p)
{
    if (Unit_TestFlagSafe(p, 0x1f) != 0 || Unit_TestFlagSafe(p, 0x46) != 0) return 1;
    return 0;
}
void Battle_InitializeUnitAiRuntime(s32 p0, O *p1, s32 p2)
{
    u8 c3, c2, c1, c0;
    s32 buf[12];
    R *r6;
    T *t;
    s32 one, size, flag, avg;
    s32 i;
    s32 n;
    s32 cnt;
    s32 sum;
    B *bb = Battle_GetContext();
    bb->f = bb->f + 1;
    BattleCalc_AcquireRuntime((u8 *)Battle_GetContext() + 0xc46c);
    r6 = UnitActor_FindByUnit((u8 *)Battle_GetContext() + 0x1b8 + 0x9c00, p0);
    if (r6->fc0 == 0) {
        Map_GetTileDimensions(&c1, &c0);
        r6->fc0 = Battle_AllocateTileSearchRequest(c1, c0);
        Battle_InitializeTileSearchRequestFromUnit(r6->fc0, p0);
        Battle_EnqueueTileSearchRequest(r6->fc0);
    }
    one = 1;
l0:
    if (Battle_IsTileSearchRequestQueued(r6->fc0) != 0) {
        p1->fn(one);
        goto l0;
    }
    Map_GetTileDimensions(&c3, &c2);
    size = (c3 * c2 - 1) * 4 + 0x10;
    t = Mem_AllocHeap5(size + 0x11000);
    gBattleCurrentUnitAiRuntime.q = t;
    MI_CpuFill8(t, 0, size + 0x11000);
    t->f0 = p0;
    t->f8 = c3;
    t->f9 = c2;
    t->fl = p2;
    t->f4 = Unit_GetBattleSlotProperty(p0, 0x2e);
    t->f5 = Unit_GetBattleSlotProperty(p0, 0x2f);
    n = 0;
    i = n;
    cnt = c3 * c2;
    goto c1;
l1:
    t->e[n * 4 + 3] = Rand_NextU32(i);
    n++;
c1:
    if (n < cnt) goto l1;
    if (Unit_TestFlag(p0, 0x20) != 0) t->fl &= ~1;
    flag = chk(p0);
    if (flag != 0) t->fl &= ~2;
    if (Battle_HasFilteredUnitWithTable20Record204Flag(t) != 0) t->fl |= 8;
    n = UnitList_CollectUnits(5, 0, buf, 0xc);
    cnt = 0;
    sum = 0;
    if (Unit_TestFlag(p0, 0x1d) != 0) {
        i = 0;
        goto c2;
    l2:
        sum += Unit_GetProperty(buf[i], 0x1d);
        cnt++;
        i++;
    c2:
        if (i < n) goto l2;
    } else if (Unit_TestFlag(p0, 0x1e) != 0) {
        i = 0;
        goto c3a;
    l3a:
        if (func_02062228(buf[i], p0) == 0) {
            sum += Unit_GetProperty(buf[i], 0x1d);
            cnt++;
        }
        i++;
    c3a:
        if (i < n) goto l3a;
    } else {
        i = 0;
        goto c3b;
    l3b:
        if (func_02062228(buf[i], p0) != 0) {
            sum += Unit_GetProperty(buf[i], 0x1d);
            cnt++;
        }
        i++;
    c3b:
        if (i < n) goto l3b;
    }
    if (cnt != 0) {
        sum = sum / cnt;
        if (sum == 0) sum = 2;
        t->f6 = (u32)Rand_NextU32(0) % (u32)sum;
    }
    avg = Battle_ResolveUnitAiProgramIndex(p0);
    t->f7e = (u8)avg;
    n = (t->f18 = FileEntry_LoadFormattedBlocking(p1, gBattleUnitAiProgramPathFormatStorage, avg, &t->fc));
    i = 0;
    cnt = ScriptVm_GetContextSizeForProgram(n, 0x1000);
    if (cnt > 0) i = cnt;
    t->f20 = Mem_AllocHeap6OrHeap5Tail(i);
    goto c4;
l4:
    p1->fn(1);
c4:
    if (BattleCalc_IsRuntimeReady((u8 *)Battle_GetContext() + 0xc46c) == 0) goto l4;
    t->f1c = Mem_AllocFromHeap(0xc, 0x1700, 4, 0);
    MI_CpuFill8((void *)t->f1c, 0xff, 0x1700);
    Battle_ResetActionCommands(Battle_GetContext());
    gBattleCurrentUnitAiRuntime.q = 0;
    gBattleCurrentUnitAiRuntime.p = t;
}
