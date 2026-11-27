#include "types.h"

typedef struct WorldMapMiniTaskContext {
    u8 pad[0xc];
    void (*yieldCallback)(s32);
} WorldMapMiniTaskContext;

extern u16 gWorldMapMiniReturnSceneSubmode;
extern void WorldMapMini_Initialize(WorldMapMiniTaskContext *);
extern void WorldMapMini_HandleCursorInput(void);
extern void WorldMapMini_UpdateAreaText(s32);
extern void WorldMapMini_Cleanup(WorldMapMiniTaskContext *);
extern u32 Pad_GetPressed(void);
extern u32 Touch_GetFlags(void);
extern s32 UiTextPanel_GetTouchStateById(s32);
extern void Sound_PlayMenuEffect(s32);

u16 WorldMapMini_Run(WorldMapMiniTaskContext *task)
{
    u32 pressedButtons;
    WorldMapMini_Initialize(task);
    for (;;) {
        pressedButtons = Pad_GetPressed();
        if (Touch_GetFlags() & 2) {
            if (UiTextPanel_GetTouchStateById(0x80) == 3) pressedButtons = 2;
        }
        if (pressedButtons & 2) {
            Sound_PlayMenuEffect(4);
            break;
        }
        WorldMapMini_HandleCursorInput();
        WorldMapMini_UpdateAreaText(1);
        task->yieldCallback(1);
    }
    WorldMapMini_Cleanup(task);
    return gWorldMapMiniReturnSceneSubmode;
}
