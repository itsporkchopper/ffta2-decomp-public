#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } ScriptArgumentAccess;
typedef struct { u8 pad[0x30]; s16 worldX; u8 pad2[2]; s16 worldZ; } ActorHorizontalPositionAccess;
typedef struct { s32 x, y, z; } FxVector3;
typedef struct { u8 pad[0xc]; void (*yield)(s32); } TaskYieldAccess;
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern s32 Battle_GetContext(void);
extern const char gBattleScriptNativeMoveUnitActorToTileArgumentFormat[];
extern ActorHorizontalPositionAccess *UnitActor_FindByUnit(s32, s32);
extern s32 VEC_Distance(FxVector3 *, FxVector3 *);
extern s32 _s32_div_f(s32, s32);
extern void UnitActor_QueuePositionMove(s32, ActorHorizontalPositionAccess *, s16, s16, s16, s32);
extern s32 UnitActor_IsQueueEmptyByUnit(s32, s32);
s32 BattleScriptNative_MoveUnitActorToTile(void *vmContext, u32 functionId)
{
    ScriptArgumentAccess *vmView = vmContext;
    s32 unit, targetTileX, targetTileY, distanceDivisor;
    FxVector3 startPosition, destinationPosition;
    ActorHorizontalPositionAccess *actor;
    s32 r;
    ScriptVm_ReadArguments(vmView, gBattleScriptNativeMoveUnitActorToTileArgumentFormat, &unit, &targetTileX, &targetTileY, &distanceDivisor);
    actor = UnitActor_FindByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, unit);
    if (actor != 0) {
        startPosition.x = actor->worldX << 12;
        startPosition.z = actor->worldZ << 12;
        destinationPosition.x = (targetTileX * 32 + 16) << 12;
        destinationPosition.z = (targetTileY * 32 + 16) << 12;
        destinationPosition.y = 0;
        startPosition.y = 0;
        r = VEC_Distance(&startPosition, &destinationPosition);
        r = _s32_div_f(r, distanceDivisor);
        UnitActor_QueuePositionMove(Battle_GetContext() + 0x1b8 + 0x9c00, actor, targetTileX * 32 + 16, targetTileY * 32 + 16, (s16)(r >> 12), 1);
        for (;;) {
            if (UnitActor_IsQueueEmptyByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, unit) != 0) break;
            (*(TaskYieldAccess **)(Battle_GetContext() + 0xc90c))->yield(1);
        }
    }
    return 2;
}
