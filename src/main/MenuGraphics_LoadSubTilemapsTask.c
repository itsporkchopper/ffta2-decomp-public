#include "types.h"

typedef struct {
    u8 pad[0x1c];
    s32 f1c;
    s32 f20;
    u8 pad2[4];
} E;

extern E gMenuGraphicsSubBg0TilemapLoadPrefix[];
extern E gMenuGraphicsSubTilemapSceneBg2TilemapResource[];
extern E gMenuGraphicsSubTilemapSceneBg3TilemapResource[];
extern s32 gMenuGraphicsSubTilemapLoadComplete;

extern void MI_CpuFill8(void *, s32, s32);
extern s32 MenuGraphics_GetSavedSubTilemapVariant(void);
extern void MenuGraphics_BeginResourceLoad(void *, s32, s32);
extern s32 MenuGraphics_FinishTilemapLoad(void *);
extern void MenuGraphics_UpdateSubTilemapSectionMasks(void);
extern void MenuGraphics_QueueSubBgTilemap(void *, s32);
extern s32 MenuGraphics_PollTilemapTransfer(void *);

typedef struct {
    u32 pad : 8;
    u32 f : 5;
} R;

typedef struct {
    u8 pad[0xc];
    void (*cb)(s32);
} W;

void MenuGraphics_LoadSubTilemapsTask(W *w)
{
    MI_CpuFill8(gMenuGraphicsSubBg0TilemapLoadPrefix, 0, 0x28);
    gMenuGraphicsSubBg0TilemapLoadPrefix[0].f1c = -1;
    gMenuGraphicsSubBg0TilemapLoadPrefix[0].f20 = 5;
    MI_CpuFill8(gMenuGraphicsSubTilemapSceneBg2TilemapResource, 0, 0x28);
    gMenuGraphicsSubBg0TilemapLoadPrefix[2].f1c = -1;
    gMenuGraphicsSubBg0TilemapLoadPrefix[2].f20 = 5;
    MI_CpuFill8(gMenuGraphicsSubTilemapSceneBg3TilemapResource, 0, 0x28);
    gMenuGraphicsSubBg0TilemapLoadPrefix[3].f1c = -1;
    gMenuGraphicsSubBg0TilemapLoadPrefix[3].f20 = 5;
    if (MenuGraphics_GetSavedSubTilemapVariant() == 0) {
        MenuGraphics_BeginResourceLoad(gMenuGraphicsSubBg0TilemapLoadPrefix, 0x15, 2);
        ((volatile R *)0x4001000)->f = 1;
    } else {
        MenuGraphics_BeginResourceLoad(gMenuGraphicsSubBg0TilemapLoadPrefix, 0x16, 2);
        ((volatile R *)0x4001000)->f = 0x1f;
    }
    MenuGraphics_BeginResourceLoad(gMenuGraphicsSubTilemapSceneBg2TilemapResource, 0x21, 2);
    MenuGraphics_BeginResourceLoad(gMenuGraphicsSubTilemapSceneBg3TilemapResource, 0x22, 2);
w1:
    if (MenuGraphics_FinishTilemapLoad(gMenuGraphicsSubBg0TilemapLoadPrefix) == 0 || MenuGraphics_FinishTilemapLoad(gMenuGraphicsSubTilemapSceneBg2TilemapResource) == 0 || MenuGraphics_FinishTilemapLoad(gMenuGraphicsSubTilemapSceneBg3TilemapResource) == 0) {
        w->cb(1);
        goto w1;
    }
    MenuGraphics_UpdateSubTilemapSectionMasks();
    MenuGraphics_QueueSubBgTilemap(gMenuGraphicsSubBg0TilemapLoadPrefix, 0);
    MenuGraphics_QueueSubBgTilemap(gMenuGraphicsSubTilemapSceneBg2TilemapResource, 2);
    MenuGraphics_QueueSubBgTilemap(gMenuGraphicsSubTilemapSceneBg3TilemapResource, 3);
w2:
    if (MenuGraphics_PollTilemapTransfer(gMenuGraphicsSubBg0TilemapLoadPrefix) == 0 || MenuGraphics_PollTilemapTransfer(gMenuGraphicsSubTilemapSceneBg2TilemapResource) == 0 || MenuGraphics_PollTilemapTransfer(gMenuGraphicsSubTilemapSceneBg3TilemapResource) == 0) {
        w->cb(1);
        goto w2;
    }
    gMenuGraphicsSubTilemapLoadComplete = 1;
}
