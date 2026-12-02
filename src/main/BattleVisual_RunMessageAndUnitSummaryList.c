#include "map_projection.h"
#include "battle_context.h"
typedef struct { u8 p[0xc]; void (*yield)(u32); } O;
typedef struct N { struct N *next; u8 p0[0xc]; u32 unit; u32 f14; u8 p1[4]; u8 type; } N;
extern void Obj_RunDismissibleMessagePrompt(u32 messageId, u32 menuCueSelector, O *yieldContext);
extern void Text_SetPrimaryArgument(u32 primaryArgument);
extern void UiWindow_CreateUnitSummary(u32 itemVisibilityMode, u32 unit);
extern s32 UiWindow_IsUnitSummaryAbsent(void);
extern u32 Unit_GetBattleSlotProperty(u32 unit, u32 propertyId);
extern void Battle_StartFourPointCameraMove(s32 destinationViewX, s32 destinationViewY, u32 stepCount);
extern s32 Battle_GetCameraMoveState(void);
extern void BattleVisual_RunUnitCommonEffectAnimationSequence(u32 unit, O *yieldContext);
extern BattleContext *Battle_GetContext(void);
extern void UnitActor_QueueStateAnimationByUnit(u8 *actorManager, u32 unit, u32 pauseAtFirstFrame);
extern s32 UnitActor_IsQueueEmptyByUnit(u8 *actorManager, u32 unit);
void BattleVisual_RunMessageAndUnitSummaryList(N *n, O *yieldContext)
{
    goto cond;
body:
    switch (n->type) {
    case 4:
        Obj_RunDismissibleMessagePrompt(0x90cf, 6, yieldContext);
        break;
    case 0:
        Text_SetPrimaryArgument(*(u16 *)((u8 *)n + 0x10));
        Obj_RunDismissibleMessagePrompt(0x9098, 5, yieldContext);
        break;
    case 1:
        Text_SetPrimaryArgument(*(u16 *)((u8 *)n + 0x10));
        Obj_RunDismissibleMessagePrompt(0x9099, 5, yieldContext);
        break;
    case 2: {
        u32 i;
        UiWindow_CreateUnitSummary(0, n->unit);
        yieldContext->yield(1);
        i = 1;
        goto c2;
    l2: yieldContext->yield(i);
    c2: if (UiWindow_IsUnitSummaryAbsent() == 0) goto l2;
        break;
    }
    case 3: {
        u32 i;
        UiWindow_CreateUnitSummary(1, n->unit);
        yieldContext->yield(1);
        i = 1;
        goto c3;
    l3: yieldContext->yield(i);
    c3: if (UiWindow_IsUnitSummaryAbsent() == 0) goto l3;
        break;
    }
    case 5:
        Text_SetPrimaryArgument(*(u16 *)((u8 *)n + 0x10));
        Obj_RunDismissibleMessagePrompt(0x90ce, 5, yieldContext);
        break;
    case 6:
        Obj_RunDismissibleMessagePrompt(0x90e5, 5, yieldContext);
        break;
    case 7:
        Obj_RunDismissibleMessagePrompt(0x90e4, 5, yieldContext);
        break;
    case 8: {
        u32 tileX, tileY, i;
        s16 screenPosition[3];
        tileX = Unit_GetBattleSlotProperty(n->unit, 0x2e);
        tileY = Unit_GetBattleSlotProperty(n->unit, 0x2f);
        Map_ProjectTileSurfacePositionUnadjustedDepth(&screenPosition[2], &screenPosition[1], &screenPosition[0], (u8)tileX, (u8)tileY);
        Battle_StartFourPointCameraMove(screenPosition[2] - 0x80, screenPosition[1] - 0x78, 0x10);
        i = 1;
        goto c8;
    l8: yieldContext->yield(i);
    c8: if (Battle_GetCameraMoveState() != 0) goto l8;
        BattleVisual_RunUnitCommonEffectAnimationSequence(n->unit, yieldContext);
        Text_SetPrimaryArgument(*(u16 *)((u8 *)n + 0x14));
        Obj_RunDismissibleMessagePrompt(0x90e6, 5, yieldContext);
        UnitActor_QueueStateAnimationByUnit((u8 *)&Battle_GetContext()->actorManager, n->unit, 0);
        i = 1;
        goto d8;
    m8: yieldContext->yield(i);
    d8: if (UnitActor_IsQueueEmptyByUnit((u8 *)&Battle_GetContext()->actorManager, n->unit) == 0) goto m8;
        break;
    }
    case 9:
        Text_SetPrimaryArgument(*(u16 *)((u8 *)n + 0x10));
        Obj_RunDismissibleMessagePrompt(0x90e7, 5, yieldContext);
        break;
    }
    n = n->next;
cond:
    if (n != 0) goto body;
}
