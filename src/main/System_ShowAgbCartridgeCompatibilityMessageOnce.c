#include "types.h"

extern s32 SaveMenu_GetMode(void);
extern s32 System_GetAgbCartridgeCompatibilityFlag(void);
extern s32 SaveData_GetFlag(s32);
extern void Graphics_RequestScreenFadeFromFlags(s32, s32, s32);
extern s32 Graphics_IsLastRequestedScreenFadeComplete(void);
extern void Sound_PlayMenuEffect(s32);
extern void Obj_ShowMessageAndWaitForInput(u8 *, s32, s32);
extern void SaveData_SetFlag(s32, s32);

void System_ShowAgbCartridgeCompatibilityMessageOnce(u8 *task, s32 cb)
{
    if (SaveMenu_GetMode() == 3) return;
    if (System_GetAgbCartridgeCompatibilityFlag() == 0) return;
    if (SaveData_GetFlag(0x37) != 0) return;
    (*(void (**)(s32))(task + 0xc))(4);
    Graphics_RequestScreenFadeFromFlags(0x20, 0xf, 0);
    for (;;) {
        if (Graphics_IsLastRequestedScreenFadeComplete() != 0) break;
        (*(void (**)(s32))(task + 0xc))(1);
    }
    (*(void (**)(s32))(task + 0xc))(cb);
    Sound_PlayMenuEffect(0x16);
    Obj_ShowMessageAndWaitForInput(task, 0x90cd, 0x50);
    SaveData_SetFlag(0x37, 1);
    SaveData_SetFlag(0x74a, 1);
    Graphics_RequestScreenFadeFromFlags(0x21, 0xf, 0);
    for (;;) {
        if (Graphics_IsLastRequestedScreenFadeComplete() != 0) return;
        (*(void (**)(s32))(task + 0xc))(1);
    }
}
