#include "types.h"
typedef struct { u8 pad[0x24]; s32 f24, f28, f2c; } B;
typedef struct { void *displayInstance; u32 f4, f8, fc, f10; u32 f14; } UnitPresentationSharedState;
typedef struct { u8 pad[8]; UnitPresentationSharedState *presentationContext; } Tk;
extern void Map_GetViewPosition(s16 *, s16 *);
extern void MTX_Identity43_(B *);
extern void MTX_Scale43_(B *, s32, s32, s32);
extern void Graphics_DrawDisplayInstance(void *, B *, u32, u32, u32, u32);
void BattleVisual_DrawUnitPresentationTask(Tk *task)
{
    UnitPresentationSharedState *sharedState = task->presentationContext;
    s16 viewX, viewY;
    B parentTransform;
    Map_GetViewPosition(&viewX, &viewY);
    MTX_Identity43_(&parentTransform);
    MTX_Scale43_(&parentTransform, 0x1000, 0x1000, 0x80000);
    parentTransform.f24 = viewX + 0x80;
    parentTransform.f28 = viewY + 0x60;
    Graphics_DrawDisplayInstance(sharedState->displayInstance, &parentTransform, 0, sharedState->f14, 1, 0x7f800);
}
