#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern u8 *Battle_GetContext(void);
extern void Battle_ResetActionCommands(u8 *p);
extern void UnitActorManager_SetUnitOrderReadinessCost(u8 *p, s32 a);
extern s32 Battle_RebuildUnitOrderList(u8 *p, s32 a);
s32 ScriptBuiltin_ResetCommandsAndRebuildUnitOrder(void *vmContext, u32 functionId)
{
    S *self = vmContext;
    Battle_ResetActionCommands(Battle_GetContext());
    UnitActorManager_SetUnitOrderReadinessCost(Battle_GetContext() + 0x1b8 + 0x9c00, 0x32);
    self->f208 = Battle_RebuildUnitOrderList(Battle_GetContext() + 0x1b8 + 0x9c00, 1);
    return 2;
}
