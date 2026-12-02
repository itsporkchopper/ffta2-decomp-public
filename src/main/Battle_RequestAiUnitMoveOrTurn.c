#include "battle_context.h"
#include "battle_action.h"
typedef struct { u8 pad[0xc0]; s32 tileSearchRequest; } UnitActorTileSearchPrefixView;
typedef struct { u8 pad[0x10]; u32 selectionResult; u32 pad14; u8 targetTileX; u8 targetTileY; u8 pad2[1]; u8 f1b; } AiQueuedCommandView;

extern u32 Unit_GetProperty(void *, s32);
extern BattleContext *Battle_GetContext(void);
extern void *UnitActor_FindByUnit(void *, void *);
extern u32 Unit_GetBattleSlotProperty(void *, s32);
extern void *Battle_GetDirectionTowardFilteredUnitOrRandom(UnitAiRuntime *);
extern void Battle_QueueAiUnitTurn(UnitAiRuntime *, void *);
extern u32 BattleSlot_GetProperty(u32, s32);
extern u32 Battle_IsActorTileAllowedBySearchAndObjects(UnitActorTileSearchPrefixView *, u32, u32, u32);
extern AiQueuedCommandView *Battle_FindFreeActionCommand(u8 *);
extern void Battle_AppendActionCommand(u8 *, AiQueuedCommandView *);

#pragma opt_lifetimes off
u32 Battle_RequestAiUnitMoveOrTurn(UnitAiRuntime *aiContext, u32 x, u32 y)
{
    u32 currentTileX;
    u32 currentTileY;
    void *t;
    u32 id;
    AiQueuedCommandView *queuedCommand;
    t = (void *)aiContext->actingUnit;
    id = Unit_GetProperty(t, 1);
    t = UnitActor_FindByUnit(&Battle_GetContext()->actorManager, t);
    currentTileX = Unit_GetBattleSlotProperty((void *)aiContext->actingUnit, 0x2e) & 0xff;
    currentTileY = Unit_GetBattleSlotProperty((void *)aiContext->actingUnit, 0x2f) & 0xff;
    if (currentTileX == x && currentTileY == y) {
        Battle_QueueAiUnitTurn(aiContext, Battle_GetDirectionTowardFilteredUnitOrRandom(aiContext));
        return 1;
    }
    if (((UnitActorTileSearchPrefixView *)t)->tileSearchRequest == 0) {
        id = 0;
    } else {
        id = Battle_IsActorTileAllowedBySearchAndObjects((UnitActorTileSearchPrefixView *)t, x, y, (u16)BattleSlot_GetProperty(id, 0x34));
        if (id != 0) {
            queuedCommand = Battle_FindFreeActionCommand((u8 *)Battle_GetContext());
            queuedCommand->f1b |= 1;
            Battle_AppendActionCommand((u8 *)Battle_GetContext(), queuedCommand);
            queuedCommand->selectionResult = 0x40000000;
            queuedCommand->targetTileX = x;
            queuedCommand->targetTileY = y;
        }
    }
    return id;
}
