#include "types.h"
#pragma opt_common_subs off
#pragma opt_lifetimes off

typedef struct { u8 pad[0xc]; void (*wait)(u32 n); } Vt;
typedef struct { u8 pad[0xc90c]; Vt *vt; } G;
typedef struct {
    u32 f0;
    u16 h4;
    u16 h6;
    void *f8;
    u8 fc[0x94];
} O;
typedef struct { u8 pad[0x21c]; void *f21c; } Obj;
typedef struct {
    u16 h0;
    u8 b2;
    u8 pad3;
    u16 h4;
    u8 pad6[0xe];
    u16 h14;
    u8 pad16a : 4;
    u8 f16 : 1;
    u8 pad16b : 3;
} R;
typedef struct {
    u8 pad0[0x10];
    u8 b10;
    u8 b11;
    u16 h12a : 3;
    u16 h12 : 5;
    u16 h12c : 8;
    u8 pad14[0x20 - 0x14];
    u32 f20;
    u8 pad24[0x2c - 0x24];
    u16 h2c;
    u16 h2e;
    u16 h30;
    u8 pad32[2];
    u8 b34;
    u8 b35;
    u16 h36;
    u32 f38;
} S;
typedef struct { u8 pad[0x1c]; float f1c; u8 pad2[4]; float f24; u8 pad3[0x3c - 0x28]; float f3c; u8 pad4[4]; float f44; u8 pad5[0x9e - 0x48]; u16 h9e; } Q;
typedef struct { u8 *a; u16 b; } T;

extern u16 BattleVisual_GetEffectiveAbilityId(S *s);
extern u16 BattleVisual_GetStoredAbilityId(S *s);
extern R *SystemData_GetAbilityVisualEntry(u32 id);
extern void AbilityEntry_GetData(u32 id);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern u8 *UnitActor_FindByUnit(void *g, u32 h);
extern s32 UnitActor_IsHideMarked(u8 *h);
extern s32 Unit_TestFlag(u32 h, u32 k);
extern void UnitActor_QueueFadeByUnit(u32 h, u32 k, u32 z);
extern u8 *Battle_GetContext(void);
extern s32 UnitActor_IsQueueEmptyByUnit(void *g, u32 h);
extern void UnitActor_SetHideMark(u8 *h, u32 z);
extern void UnitActor_SetVisible(u8 *h, u32 z);
extern void UnitActor_SetAnimationPaused(u8 *h, u32 z);
extern void BattleVisual_PlayFlaggedUnitEffects(S *s, Vt *v);
extern void BattleVisual_PlayAnimationAndUnitEffect(u32 a, u32 b, u32 c, Vt *v);
extern s32 BattleVisual_UsesReactionAbilityPresentation(S *s);
extern s32 Battle_UsesItemArcTargetResolution(u32 a, u32 b);
extern s32 Battle_UsesTypeTwentyFourItemArrowCurve(u32 a, u32 b);
extern Q *Battle_GetPrimaryActionUnitList(S *s);
extern void Unit_GetTilePosition(u32 h, u8 *a, u8 *b);
extern void Battle_LoadArrowFrameFromTilePositions(u32 a, u32 b, u32 c, u32 d, u32 e, Vt *v);
extern void Battle_LoadArrowFrameFromWorldPositions(u32 a, u32 b, u32 c, u32 d, u32 e, Vt *v);
extern float _fmul(float a, float b);
extern s32 _ffix(float a);
extern void *File_ReadAllocated(void *a, void *b, Vt *v, u32 z);
extern void *ScriptVm_Create(void *a, u32 b, void *c);
extern void OS_SPrintf(void *d, const void *s, u32 a);
extern const u8 gBattleMburstScriptPath[];
extern const u8 gBattleSpaScriptPathFmt[];
extern const u8 gBattleVisualActionAnimationScriptArgumentFormat[];
extern void BattleScript_DispatchNative(void);
extern u16 Map_ClassifyTileHeightDifference(u32 a, u32 b, u32 c, u32 d);
extern u32 UnitActor_PrepareWeaponAnimationLayers(void *g, u8 *h, u32 a, u16 b, u16 c, u8 d, s32 e, Vt *v);
extern void ResourceHeap_EnsureAllocatedRegion(void);
extern s32 BattleVisual_UsesActionAnimationEffects(S *s);
extern void BattleVisual_RequestActionItemEffectResources(S *s, void *l);
extern s32 BattleVisual_AreEffectHandlesReadyOrAbsent(void *l);
extern void BattleVisual_CreateItemEffectInstances(S *s, void *l);
extern void UnitActor_QueueTurnByUnit(u32 h, u32 a, u32 n);
extern u32 UnitActor_PrepareAbilityAnimation(void *g, u8 *h, u32 a, u32 b, u32 c, s32 *d, Vt *v);
extern void UnitActor_QueueAnimationByUnit(u32 a, u32 b, u32 c, u8 d, u32 e);
extern void UnitActor_QueueAnimationWaitByUnit(u32 h);
extern void *Task_Create(u32 a, void *cb, u32 b, u32 c);
extern void BattleVisual_PlayActorAnimationSoundsTask(void *v);
extern void *BattleScript_LoadProgramAndCreateVm(Vt *v, u32 a);
extern void ScriptVm_PushArguments(void *o, const void *f, u32 a, u32 b);
extern s32 ScriptVm_CallFunction(void *o, u32 a, u32 b);
extern u32 Efx_RequestMagicResource(u32 a, u32 b);
extern void Efx_WaitForHandleReadyOrAbsent(u32 a, Vt *v);
extern void Task_Kill(void *p);

#define WAIT_FREE() do { a0->vt->wait(1); } while (*(s32 *)(Battle_GetContext() + 0x3000 + 0xdd0) != 0)
#define WAIT_LOAD(n) goto c##n; b##n: a0->vt->wait(1); c##n: if (UnitActor_IsQueueEmptyByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, s->f38) == 0) goto b##n;

u32 BattleVisual_PrepareAndPlayActionAnimations(G *a0, S *s, O *o)
{
    struct { u8 pb[4]; s32 xx; u32 x; s32 flag; T tt; u8 buf[0x40]; } l;
    void *t;
    R *r;
    u8 *h;
    u32 id;

    l.flag = 0;
    id = BattleVisual_GetEffectiveAbilityId(s);
    if (s->h2c & 0x10) id = s->h36;
    r = SystemData_GetAbilityVisualEntry(id);
    MI_CpuFill8(o, 0, 0xa0);
    *(u32 *)o->fc = 0;
    t = 0;
    if (s->f38 != 0) {
        h = UnitActor_FindByUnit((u8 *)a0 + 0x1b8 + 0x9c00, s->f38);
        if (UnitActor_IsHideMarked(h) != 0) {
            if (Unit_TestFlag(s->f38, 0xe) == 0) {
                UnitActor_QueueFadeByUnit(s->f38, 0x10, 1);
                WAIT_LOAD(1)
                UnitActor_SetHideMark(h, 0);
                UnitActor_SetVisible(h, 1);
                UnitActor_QueueFadeByUnit(s->f38, 0x10, 0);
                WAIT_LOAD(2)
                UnitActor_SetAnimationPaused(h, 1);
            }
        }
    }
    BattleVisual_PlayFlaggedUnitEffects(s, a0->vt);
    if (s->h2c & 4) BattleVisual_PlayAnimationAndUnitEffect(s->f38, 3, s->b34, a0->vt);
    if (BattleVisual_UsesReactionAbilityPresentation(s) != 0) goto end;
    if (Battle_UsesItemArcTargetResolution(s->h2e, id) != 0) {
        Q *q = Battle_GetPrimaryActionUnitList(s);
        if (q == 0) {
            Unit_GetTilePosition(s->f38, &l.pb[3], &l.pb[2]);
            Battle_LoadArrowFrameFromTilePositions(l.pb[3], l.pb[2], s->b10, s->b11, 0, a0->vt);
        } else {
            s32 v0 = _ffix(_fmul(100.0f, q->f1c));
            s32 v1 = _ffix(_fmul(100.0f, q->f24));
            s32 v2 = _ffix(_fmul(100.0f, q->f3c));
            s32 v3 = _ffix(_fmul(100.0f, q->f44));
            Battle_LoadArrowFrameFromWorldPositions((s16)v0, (s16)v1, (s16)v2, (s16)v3, 0, a0->vt);
        }
    } else if (Battle_UsesTypeTwentyFourItemArrowCurve(s->h2e, id) != 0) {
        Battle_LoadArrowFrameFromTilePositions(0, 0, 0, 0, 1, a0->vt);
    }
    if (s->b35 != 7 && s->b35 != 8) goto notgame;
    o->f8 = ScriptVm_Create(File_ReadAllocated((void *)gBattleMburstScriptPath, &l.x, a0->vt, 1), 0x800, BattleScript_DispatchNative);
    goto afterstr;
notgame:
    {
        u32 k = s->h12;
        if (k != 0 && k <= 4) {
            OS_SPrintf(l.buf, gBattleSpaScriptPathFmt, k);
            o->f8 = ScriptVm_Create(File_ReadAllocated(l.buf, &l.xx, a0->vt, 1), 0x800, BattleScript_DispatchNative);
        }
    }
afterstr:
    o->h4 = 0xff;
    if (s->f38 != 0 && s->b35 != 4 && s->b35 != 5 && s->b35 != 6) {
        u8 *hh = UnitActor_FindByUnit((u8 *)a0 + 0x1b8 + 0x9c00, s->f38);
        u16 r9;
        Q *q;
        Unit_GetTilePosition(s->f38, &l.pb[1], &l.pb[0]);
        o->h6 = Map_ClassifyTileHeightDifference(l.pb[1], l.pb[0], s->b10, s->b11);
        r9 = 0;
        q = Battle_GetPrimaryActionUnitList(s);
        if (q != 0) {
            if (s->b35 == 1) r9 = q->h9e;
        }
        if ((s->h2c & 1) && s->h30 == 0x340) {
            o->h4 = 0xfffe;
        } else {
            u32 r10 = s->b35 == 1;
            u16 cc = BattleVisual_GetStoredAbilityId(s);
            o->h4 = UnitActor_PrepareWeaponAnimationLayers((u8 *)a0 + 0x1b8 + 0x9c00, hh, s->h2e, r9, cc, (u8)o->h6, r10, a0->vt);
        }
        if (r->f16) {
            ResourceHeap_EnsureAllocatedRegion();
            if (r->h4 == 0xffff || r->h4 == 0xfffd) {
                if (BattleVisual_UsesActionAnimationEffects(s) != 0) BattleVisual_RequestActionItemEffectResources(s, o->fc);
            }
            do { a0->vt->wait(1); } while (BattleVisual_AreEffectHandlesReadyOrAbsent(o->fc) == 0);
        }
        if (r->h4 == 0xffff || r->h4 == 0xfffd) {
            WAIT_FREE();
            a0->vt->wait(1);
            BattleVisual_CreateItemEffectInstances(s, o->fc);
            a0->vt->wait(1);
        }
        if (s->f20 == 0) {
            UnitActor_QueueTurnByUnit(s->f38, s->b34, 4);
            do { a0->vt->wait(1); } while (UnitActor_IsQueueEmptyByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, s->f38) == 0);
            WAIT_FREE();
            return 0;
        }
    }
    {
        u32 r5;
        AbilityEntry_GetData((u16)s->f20);
        h = UnitActor_FindByUnit((u8 *)a0 + 0x1b8 + 0x9c00, s->f38);
        if (h != 0 && s->b35 != 4 && s->b35 != 5 && s->b35 != 6) {
            if ((s->h2c & 1) && s->h30 == 0x340) {
                r5 = 7;
            } else {
                r5 = UnitActor_PrepareAbilityAnimation((u8 *)a0 + 0x1b8 + 0x9c00, h, s->h2e, (u16)s->f20, BattleVisual_GetStoredAbilityId(s), &l.flag, a0->vt);
            }
        } else {
            r5 = 0xff;
        }
        if (s->f38 != 0) UnitActor_QueueTurnByUnit(s->f38, s->b34, 4);
        if (r5 != 0xff) {
            u8 *r9;
            WAIT_FREE();
            do { a0->vt->wait(1); } while (UnitActor_IsQueueEmptyByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, s->f38) == 0);
            if (s->b35 != 4 && s->b35 != 5 && s->b35 != 6) {
                void *th;
                u8 *st;
                r9 = UnitActor_FindByUnit((u8 *)a0 + 0x1b8 + 0x9c00, s->f38);
                UnitActor_QueueAnimationByUnit(s->f38, r5, s->b34, l.flag != 0 ? 0x40 : 0, 0);
                goto cA;
bA: a0->vt->wait(1);
cA: if (UnitActor_IsQueueEmptyByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, s->f38) == 0) goto bA;
                UnitActor_QueueAnimationWaitByUnit(s->f38);
                st = Battle_GetContext();
                *(s8 *)(st + 0xc000 + 0x93c) = *(s8 *)(st + 0xc900 + 0x3c) + 1;
                th = Task_Create(0xc, BattleVisual_PlayActorAnimationSoundsTask, 0x400, 0xa9);
                ((T **)th)[2] = &l.tt;
                l.tt.a = r9;
                t = th;
                l.tt.b = s->h2e;
            }
        }
    }
    if (s->b35 != 7 && s->b35 != 8 && r->h14 != 0) {
        if (BattleVisual_UsesActionAnimationEffects(s) != 0) o->f8 = BattleScript_LoadProgramAndCreateVm(a0->vt, r->h14);
    }
    o->f0 = 0;
    if (r->h0 != 0 && BattleVisual_UsesActionAnimationEffects(s) != 0) {
        Obj *ob = o->f8;
        u32 r5 = r->b2;
        if (ob != 0) {
            ob->f21c = BattleScript_DispatchNative;
            ScriptVm_PushArguments(o->f8, gBattleVisualActionAnimationScriptArgumentFormat, s->f38, s->b34);
            {
                s32 n = ScriptVm_CallFunction(o->f8, 0, 1);
                if (n > 0) r5 = (u8)n;
            }
        }
        if (s->b35 == 5) o->f0 = Efx_RequestMagicResource(0x80, r5);
        else if (s->b35 == 6) o->f0 = Efx_RequestMagicResource(0x146, r5);
        else o->f0 = Efx_RequestMagicResource(r->h0, r5);
    }
    if (o->f0 != 0) Efx_WaitForHandleReadyOrAbsent(o->f0, a0->vt);
    WAIT_FREE();
    if (s->f38 != 0) {
        do { a0->vt->wait(1); } while (UnitActor_IsQueueEmptyByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, s->f38) == 0);
    }
    if (t != 0) {
        u8 *st;
        a0->vt->wait(1);
        Task_Kill(t);
        st = Battle_GetContext();
        *(s8 *)(st + 0xc000 + 0x93c) = *(s8 *)(st + 0xc900 + 0x3c) - 1;
    }
end:
    return o->f0;
}
