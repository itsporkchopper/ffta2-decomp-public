#include "types.h"
typedef struct { u8 p[0xc]; void (*yieldCallback)(s32); } WorldMapScreenFadeTaskView;
extern void Graphics_RequestScreenFadeFromFlags(u32 fadeFlags, u32 fadeDuration, u32 unusedParameter);
extern s32 Graphics_IsLastRequestedScreenFadeComplete(void);
void WorldMap_RunScreenFade(WorldMapScreenFadeTaskView *task, u32 fadeFlags)
{
    Graphics_RequestScreenFadeFromFlags(fadeFlags, 0x10, 0);
    for (;;) {
        if (Graphics_IsLastRequestedScreenFadeComplete() != 0) return;
        task->yieldCallback(1);
    }
}
