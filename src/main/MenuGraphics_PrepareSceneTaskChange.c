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
extern s32 gMenuGraphicsSceneTaskRestartPending;
extern s32 MenuGraphics_ResolveSceneIndex(s32);
extern void Task_Kill(s32);
extern void MenuGraphics_ReleaseSubScreenBgAndObjResources(void);

void MenuGraphics_PrepareSceneTaskChange(s32 a)
{
    s32 cur = gMenuGraphicsSceneTaskIndex;
    s32 nxt = MenuGraphics_ResolveSceneIndex(a);
    s32 c1 = gMenuGraphicsSceneTaskDescriptorIndices[cur];
    E14 *e = &gMenuGraphicsSceneTaskDescriptors[c1];
    s32 c2 = gMenuGraphicsSceneTaskDescriptorIndices[nxt];
    if (gMenuGraphicsSceneTaskHandle != 0) {
        if (e->f8 != 0) {
            e->f8();
        }
        Task_Kill(gMenuGraphicsSceneTaskHandle);
        gMenuGraphicsSceneTaskHandle = 0;
    }
    gMenuGraphicsSceneTaskIndex = nxt;
    gMenuGraphicsSceneTaskRestartPending = 1;
    if (cur == 0xd && nxt == 6) {
        gMenuGraphicsSceneTaskRestartPending = 0;
    } else if (c1 == 3 && c2 != 3) {
        MenuGraphics_ReleaseSubScreenBgAndObjResources();
    }
    if (cur == 3) {
        if (nxt == 0xb || nxt == 0x14) {
            gMenuGraphicsSceneTaskRestartPending = 0;
        }
    }
}
