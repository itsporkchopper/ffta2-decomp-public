#include "types.h"

typedef struct {
    s32 paletteAnimationPosition;
    s8 paletteAnimationStep;
} MenuGraphicsSubPaletteAnimationStatePrefixView;

typedef struct {
    u8 pad[0x32];
    u8 paletteLowerBoundVisitCount;
    u8 spriteAnimationTick;
    s32 paletteUpdateCount;
} MenuGraphicsSubTilemapAnimationCountersPrefixView;

extern MenuGraphicsSubPaletteAnimationStatePrefixView gMenuGraphicsSubPaletteAnimationStateStorage;
extern s32 gMenuGraphicsSubTilemapLoadComplete;
extern MenuGraphicsSubTilemapAnimationCountersPrefixView gMenuGraphicsSubTilemapSceneControl;

extern void MenuGraphics_GetSavedSubTilemapVariant(void);
extern void MenuGraphics_LoadSubTilemapsTask(void *);
extern void Task_Create(s32, void *, s32, s32);

void MenuGraphics_StartSubTilemapLoadTask(void)
{
    MenuGraphics_GetSavedSubTilemapVariant();
    gMenuGraphicsSubTilemapLoadComplete = 0;
    gMenuGraphicsSubPaletteAnimationStateStorage.paletteAnimationPosition = 0x1c;
    gMenuGraphicsSubPaletteAnimationStateStorage.paletteAnimationStep = -1;
    gMenuGraphicsSubTilemapSceneControl.paletteLowerBoundVisitCount = 0;
    gMenuGraphicsSubTilemapSceneControl.spriteAnimationTick = 0;
    gMenuGraphicsSubTilemapSceneControl.paletteUpdateCount = 0;
    Task_Create(3, MenuGraphics_LoadSubTilemapsTask, 0x400, 0xbc);
}
