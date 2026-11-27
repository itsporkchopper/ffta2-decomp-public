#include "types.h"

typedef struct {
    u32 pad[3];
    void (*cb)(s32);
} Cb;

extern s32 gMenuGraphicsSceneTaskIndex;
extern s32 gMenuGraphicsSceneTaskHandle;
extern s32 gMenuGraphicsSceneTaskRestartPending;
extern void MenuGraphics_LoadLocalizedIndex(Cb *);
extern void MenuGraphics_InitializeSceneTaskTables(void);
extern s32 Scene_GetCurrentId(void);
extern s32 MenuGraphics_ResolveSceneIndex(s32);
extern void MenuGraphics_StartSceneTaskAndClearRestartGate(void);

void MenuGraphics_RunSceneTaskDispatcher(Cb *p)
{
    gMenuGraphicsSceneTaskIndex = 0;
    gMenuGraphicsSceneTaskHandle = 0;
    gMenuGraphicsSceneTaskRestartPending = 0;
    MenuGraphics_LoadLocalizedIndex(p);
    MenuGraphics_InitializeSceneTaskTables();
    for (;;) {
        if (gMenuGraphicsSceneTaskRestartPending != 0) {
            if (gMenuGraphicsSceneTaskIndex == MenuGraphics_ResolveSceneIndex(Scene_GetCurrentId())) {
                MenuGraphics_StartSceneTaskAndClearRestartGate();
            }
        }
        p->cb(1);
    }
}
