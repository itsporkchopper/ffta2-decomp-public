#include "types.h"

typedef struct { u8 pad[0xc]; void (*wait)(u32 n); } V;

extern void UnitActor_QueueTurnByUnit(u32 a, u32 c, u32 n);
extern void UnitActor_QueueAnimationByUnit(u32 a, u32 b, u32 c, u32 z, u32 y);
extern u32 Unit_GetDirection(u32 a);
extern u8 *Battle_GetContext(void);
extern s32 UnitActor_IsQueueEmptyByUnit(void *p, u32 a);
extern u32 Unit_GetProperty(u32 a, u32 k);
extern u32 EfxCommon_CreateSingleTargetInstance(u32 a);
extern s32 Efx_IsHandleFinished(u32 h);

void BattleVisual_PlayAnimationAndUnitEffect(u32 a, u32 b, u32 c, V *v)
{
    u32 h;
    if (c != 0xff) {
        UnitActor_QueueTurnByUnit(a, c, 4);
        UnitActor_QueueAnimationByUnit(a, b, c, 0, 0);
    } else {
        UnitActor_QueueAnimationByUnit(a, b, Unit_GetDirection(a), 0, 0);
    }
    do {
        v->wait(1);
    } while (UnitActor_IsQueueEmptyByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, a) == 0);
    h = EfxCommon_CreateSingleTargetInstance((u8)Unit_GetProperty(a, 2));
    do {
        v->wait(1);
    } while (Efx_IsHandleFinished(h) == 0);
}
