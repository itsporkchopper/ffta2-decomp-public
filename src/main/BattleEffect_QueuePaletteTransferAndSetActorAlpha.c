#include "types.h"
typedef struct { u8 pad[0xfe]; u8 f:1; u8 skip:1; } O;
extern u32 gBattleEffectActorPaletteTransfersEnabled;
extern void TransferQueue_Push(u32, u32, u32, u32);
extern void UnitActor_SetAlpha(u32, u32);
void BattleEffect_QueuePaletteTransferAndSetActorAlpha(O *o, u32 a, u32 b, u32 c, u32 d, u8 e)
{
    if (o->skip == 1) return;
    if (gBattleEffectActorPaletteTransfersEnabled != 0) TransferQueue_Push(1, b, c, d);
    UnitActor_SetAlpha(a, e);
}
