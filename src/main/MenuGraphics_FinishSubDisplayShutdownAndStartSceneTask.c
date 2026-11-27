#include "types.h"
extern struct { u8 pad[0x28]; s32 f28; } data_02130174;
extern s32 MenuGraphics_PollShutdownAfterFade(void);
extern void func_020ebd50(s32);
extern void MenuGraphics_StartSceneTask(void);
s32 MenuGraphics_FinishSubDisplayShutdownAndStartSceneTask(void) {
    if (MenuGraphics_PollShutdownAfterFade() == 0) {
        return 0;
    }
    func_020ebd50(1);
    MenuGraphics_StartSceneTask();
    data_02130174.f28 = 0;
    return 1;
}
