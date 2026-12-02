#include "battle_action.h"
typedef struct { u8 p[0x10]; u32 selectionResult; u8 p2[4]; u8 targetTileX; u8 targetTileY; u8 requestedDirection; u8 b1b; } AiQueuedCommandView;
extern u8 *Battle_GetContext(void);
extern AiQueuedCommandView *Battle_FindFreeActionCommand(u8 *battleContext);
extern void Battle_AppendActionCommand(u8 *battleContext, AiQueuedCommandView *actionCommand);
s32 Battle_QueueAiUnitTurn(UnitAiRuntime *aiContext, u8 direction)
{
    AiQueuedCommandView *queuedCommand = Battle_FindFreeActionCommand(Battle_GetContext());
    queuedCommand->b1b |= 1;
    queuedCommand->requestedDirection = direction;
    Battle_AppendActionCommand(Battle_GetContext(), queuedCommand);
    queuedCommand->selectionResult = 0;
    return 1;
}
