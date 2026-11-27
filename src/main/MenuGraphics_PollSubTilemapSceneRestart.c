#include "types.h"
extern struct { u8 pad[0x4c]; s32 f4c; } data_0211d2ac;
extern s32 MenuGraphics_PollShutdownAfterFade(void);
extern void MenuGraphics_StartSceneTask(void);
extern s32 MenuGraphics_IsSubTilemapSceneReady(void);
s32 MenuGraphics_PollSubTilemapSceneRestart(void) {
    if (data_0211d2ac.f4c != 0) {
        if (MenuGraphics_PollShutdownAfterFade() == 0) {
            return 0;
        }
        MenuGraphics_StartSceneTask();
        data_0211d2ac.f4c = 0;
        return 0;
    }
    if (MenuGraphics_IsSubTilemapSceneReady() == 0) {
        return 0;
    }
    data_0211d2ac.f4c = 1;
    return 1;
}
