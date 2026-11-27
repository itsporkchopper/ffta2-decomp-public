#include "types.h"

#pragma opt_propagation off

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fc;
    s16 f10;
    s16 f12;
} E14;

extern s32 gMenuGraphicsSceneTaskIndex;
extern s32 gMenuGraphicsSceneTaskDescriptorIndices[];
extern E14 gMenuGraphicsSceneTaskDescriptors[];
extern s32 gMenuGraphicsSceneTaskHandle;
extern s32 gMenuGraphicsSceneTaskRestartPending;
extern s32 Task_Create(s32, s32, s32, s32);

void MenuGraphics_StartSceneTaskAndClearRestartGate(void)
{
    s32 i = gMenuGraphicsSceneTaskDescriptorIndices[gMenuGraphicsSceneTaskIndex];
    E14 *e = &gMenuGraphicsSceneTaskDescriptors[i];
    if (e->f4 != 0) {
        gMenuGraphicsSceneTaskHandle = Task_Create(e->f0, e->f4, e->fc, e->f10);
    }
    gMenuGraphicsSceneTaskRestartPending = 0;
}
