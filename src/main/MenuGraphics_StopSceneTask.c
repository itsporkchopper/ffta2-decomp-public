#include "types.h"

typedef struct {
    s32 f0;
    s32 f4;
    void (*f8)(void);
    s32 fc;
    s16 f10;
    s16 f12;
} E14;

extern s32 gMenuGraphicsSceneTaskIndex;
extern s32 gMenuGraphicsSceneTaskDescriptorIndices[];
extern E14 gMenuGraphicsSceneTaskDescriptors[];
extern s32 gMenuGraphicsSceneTaskHandle;
extern void Task_Kill(s32);
extern void MenuGraphics_ReleaseSubScreenBgAndObjResources(void);

void MenuGraphics_StopSceneTask(void)
{
    s32 i = gMenuGraphicsSceneTaskDescriptorIndices[gMenuGraphicsSceneTaskIndex];
    E14 *e = &gMenuGraphicsSceneTaskDescriptors[i];
    if (gMenuGraphicsSceneTaskHandle != 0) {
        if (e->f8 != 0) {
            e->f8();
        }
        Task_Kill(gMenuGraphicsSceneTaskHandle);
        gMenuGraphicsSceneTaskHandle = 0;
    }
    if (i == 3) {
        MenuGraphics_ReleaseSubScreenBgAndObjResources();
    }
}
