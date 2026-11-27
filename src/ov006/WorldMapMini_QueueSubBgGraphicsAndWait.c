#include "types.h"

typedef struct C {
    u8 pad[0xc];
    void (*cb)(s32);
} C;

typedef struct G {
    u8 pad0[0x448];
    u8 f448[0x24];
    u8 f46c[0x24];
    u8 f490[0x28];
    u8 f4b8[1];
} G;

extern G *gWorldMapMiniRuntimeState;
extern void MenuGraphics_QueueSubBgPalette(void *);
extern void MenuGraphics_QueueSubBgCharacters(void *, s32);
extern void MenuGraphics_QueueSubBgTilemap(void *, s32);
extern s32 MenuGraphics_PollPaletteTransfer(void *);
extern s32 MenuGraphics_PollCharacterTransfer(void *);
extern s32 MenuGraphics_PollTilemapTransfer(void *);

void WorldMapMini_QueueSubBgGraphicsAndWait(C *c)
{
    MenuGraphics_QueueSubBgPalette(gWorldMapMiniRuntimeState->f448);
    MenuGraphics_QueueSubBgCharacters(gWorldMapMiniRuntimeState->f46c, 0);
    MenuGraphics_QueueSubBgTilemap(gWorldMapMiniRuntimeState->f490, 0);
    MenuGraphics_QueueSubBgTilemap(gWorldMapMiniRuntimeState->f4b8, 2);
w:
    if (MenuGraphics_PollPaletteTransfer(gWorldMapMiniRuntimeState->f448) == 0
        || MenuGraphics_PollCharacterTransfer(gWorldMapMiniRuntimeState->f46c) == 0
        || MenuGraphics_PollTilemapTransfer(gWorldMapMiniRuntimeState->f490) == 0
        || MenuGraphics_PollTilemapTransfer(gWorldMapMiniRuntimeState->f4b8) == 0) {
        c->cb(1);
        goto w;
    }
}
