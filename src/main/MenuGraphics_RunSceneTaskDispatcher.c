#include "types.h"

typedef struct {
    u32 pad[3];
    void (*cb)(s32);
} Cb;

extern s32 data_0213210c;
extern s32 data_02132108;
extern s32 data_02132104;
extern void MenuGraphics_LoadLocalizedIndex(Cb *);
extern void MenuGraphics_InitializeSceneTaskTables(void);
extern s32 Scene_GetCurrentId(void);
extern s32 MenuGraphics_ResolveSceneIndex(s32);
extern void MenuGraphics_StartSceneTaskAndClearRestartGate(void);

void MenuGraphics_RunSceneTaskDispatcher(Cb *p)
{
    data_0213210c = 0;
    data_02132108 = 0;
    data_02132104 = 0;
    MenuGraphics_LoadLocalizedIndex(p);
    MenuGraphics_InitializeSceneTaskTables();
    for (;;) {
        if (data_02132104 != 0) {
            if (data_0213210c == MenuGraphics_ResolveSceneIndex(Scene_GetCurrentId())) {
                MenuGraphics_StartSceneTaskAndClearRestartGate();
            }
        }
        p->cb(1);
    }
}
