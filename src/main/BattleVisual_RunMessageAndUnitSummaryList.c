#include "types.h"
typedef struct { u8 p[0xc]; void (*f)(u32); } O;
typedef struct N { struct N *next; u8 p0[0xc]; u32 f10; u32 f14; u8 p1[4]; u8 type; } N;
extern void Obj_RunDismissibleMessagePrompt(u32 a, u32 b, O *o);
extern void Text_SetPrimaryArgument(u32 a);
extern void UiWindow_CreateUnitSummary(u32 a, u32 b);
extern s32 UiWindow_IsUnitSummaryAbsent(void);
extern u32 Unit_GetBattleSlotProperty(u32 a, u32 b);
extern void Map_ProjectTileSurfacePositionUnadjustedDepth(s16 *a, s16 *b, s16 *c, u32 d, u32 e);
extern void Battle_StartFourPointCameraMove(s32 a, s32 b, u32 c);
extern s32 Battle_GetCameraMoveState(void);
extern void BattleVisual_RunUnitCommonEffectAnimationSequence(u32 a, O *o);
extern u8 *Battle_GetContext(void);
extern void UnitActor_QueueStateAnimationByUnit(u8 *p, u32 a, u32 b);
extern s32 UnitActor_IsQueueEmptyByUnit(u8 *p, u32 a);
void BattleVisual_RunMessageAndUnitSummaryList(N *n, O *o)
{
    goto cond;
body:
    switch (n->type) {
    case 4:
        Obj_RunDismissibleMessagePrompt(0x90cf, 6, o);
        break;
    case 0:
        Text_SetPrimaryArgument(*(u16 *)((u8 *)n + 0x10));
        Obj_RunDismissibleMessagePrompt(0x9098, 5, o);
        break;
    case 1:
        Text_SetPrimaryArgument(*(u16 *)((u8 *)n + 0x10));
        Obj_RunDismissibleMessagePrompt(0x9099, 5, o);
        break;
    case 2: {
        u32 i;
        UiWindow_CreateUnitSummary(0, n->f10);
        o->f(1);
        i = 1;
        goto c2;
    l2: o->f(i);
    c2: if (UiWindow_IsUnitSummaryAbsent() == 0) goto l2;
        break;
    }
    case 3: {
        u32 i;
        UiWindow_CreateUnitSummary(1, n->f10);
        o->f(1);
        i = 1;
        goto c3;
    l3: o->f(i);
    c3: if (UiWindow_IsUnitSummaryAbsent() == 0) goto l3;
        break;
    }
    case 5:
        Text_SetPrimaryArgument(*(u16 *)((u8 *)n + 0x10));
        Obj_RunDismissibleMessagePrompt(0x90ce, 5, o);
        break;
    case 6:
        Obj_RunDismissibleMessagePrompt(0x90e5, 5, o);
        break;
    case 7:
        Obj_RunDismissibleMessagePrompt(0x90e4, 5, o);
        break;
    case 8: {
        u32 a, b, i;
        s16 p[3];
        a = Unit_GetBattleSlotProperty(n->f10, 0x2e);
        b = Unit_GetBattleSlotProperty(n->f10, 0x2f);
        Map_ProjectTileSurfacePositionUnadjustedDepth(&p[2], &p[1], &p[0], (u8)a, (u8)b);
        Battle_StartFourPointCameraMove(p[2] - 0x80, p[1] - 0x78, 0x10);
        i = 1;
        goto c8;
    l8: o->f(i);
    c8: if (Battle_GetCameraMoveState() != 0) goto l8;
        BattleVisual_RunUnitCommonEffectAnimationSequence(n->f10, o);
        Text_SetPrimaryArgument(*(u16 *)((u8 *)n + 0x14));
        Obj_RunDismissibleMessagePrompt(0x90e6, 5, o);
        UnitActor_QueueStateAnimationByUnit(Battle_GetContext() + 0x9db8, n->f10, 0);
        i = 1;
        goto d8;
    m8: o->f(i);
    d8: if (UnitActor_IsQueueEmptyByUnit(Battle_GetContext() + 0x9db8, n->f10) == 0) goto m8;
        break;
    }
    case 9:
        Text_SetPrimaryArgument(*(u16 *)((u8 *)n + 0x10));
        Obj_RunDismissibleMessagePrompt(0x90e7, 5, o);
        break;
    }
    n = n->next;
cond:
    if (n != 0) goto body;
}
