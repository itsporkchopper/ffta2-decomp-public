#include "types.h"
typedef struct { u8 pad[0xc93c]; s8 b; } G;
typedef struct { u8 pad[0xe0]; s32 frameRuntime; void *drawTask; } O;
extern void Task_Kill(void *a);
extern void SpriteFrame_FreeRuntime(s32 h);
extern G *Battle_GetContext(void);
void DropItemRenderer_Destroy(O *renderer)
{
    s32 frameRuntime;
    Task_Kill(renderer->drawTask);
    frameRuntime = renderer->frameRuntime;
    if (frameRuntime == -1 && frameRuntime == 0) {} else SpriteFrame_FreeRuntime(frameRuntime);
    Battle_GetContext()->b--;
}
