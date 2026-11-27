#include "types.h"

typedef struct {
    s32 f0;
    s8 f4;
} A;

typedef struct {
    u8 pad[0x32];
    u8 f32;
    u8 f33;
    s32 f34;
} B;

extern A gMenuGraphicsSubPaletteAnimationStateStorage;
extern s32 gMenuGraphicsSubTilemapLoadComplete;
extern B gMenuGraphicsSubTilemapSceneControl;

extern void MenuGraphics_GetSavedSubTilemapVariant(void);
extern void MenuGraphics_LoadSubTilemapsTask(void *);
extern void Task_Create(s32, void *, s32, s32);

void MenuGraphics_StartSubTilemapLoadTask(void)
{
    MenuGraphics_GetSavedSubTilemapVariant();
    gMenuGraphicsSubTilemapLoadComplete = 0;
    gMenuGraphicsSubPaletteAnimationStateStorage.f0 = 0x1c;
    gMenuGraphicsSubPaletteAnimationStateStorage.f4 = -1;
    gMenuGraphicsSubTilemapSceneControl.f32 = 0;
    gMenuGraphicsSubTilemapSceneControl.f33 = 0;
    gMenuGraphicsSubTilemapSceneControl.f34 = 0;
    Task_Create(3, MenuGraphics_LoadSubTilemapsTask, 0x400, 0xbc);
}
