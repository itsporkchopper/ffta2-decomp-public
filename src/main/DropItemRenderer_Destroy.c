#include "battle_context.h"
typedef struct { u8 pad[0xe0]; s32 frameRuntime; void *drawTask; } DropItemRendererView;
extern void Task_Kill(void *task);
extern void SpriteFrame_FreeRuntime(s32 frameSet);
extern BattleContext *Battle_GetContext(void);
void DropItemRenderer_Destroy(DropItemRendererView *renderer)
{
    s32 frameRuntime;
    Task_Kill(renderer->drawTask);
    frameRuntime = renderer->frameRuntime;
    if (frameRuntime == -1 && frameRuntime == 0) {} else SpriteFrame_FreeRuntime(frameRuntime);
    Battle_GetContext()->runtimeActivityCount--;
}
