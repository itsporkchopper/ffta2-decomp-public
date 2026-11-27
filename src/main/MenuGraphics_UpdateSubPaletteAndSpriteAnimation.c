#include "types.h"
typedef struct { u8 a, b; } Pr;
typedef struct { Pr p[10]; } Tab;
typedef struct { u32 pad0; u16 *f4; u8 pad8[0x2a]; u8 b32; u8 b33; u32 f34; } G;
typedef struct { u32 pos; s8 dir; } A;
typedef struct { u32 pad[3]; u8 *f0c; } H;
extern G gMenuGraphicsSubTilemapSceneControl;
extern A gMenuGraphicsSubPaletteAnimationStateStorage;
extern H gMenuGraphicsSubTilemapSceneSpriteResource;
extern const Tab gMenuGraphicsAnimatedSubSpriteYPositions;
extern s32 MenuGraphics_GetSavedSubTilemapVariant(void);
extern s32 EventScript_GetSavedEventState(void);
extern void TransferQueue_Push(s32 a, s32 b, void *c, s32 d);
extern s32 Graphics_IsScreenFadeComplete(s32 a);
extern void MenuGraphics_DrawSubSprites(s32 a, void *b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h);
extern void G2x_SetBlendAlpha_(u32 a, s32 b, s32 c, s32 d, s32 e);
void MenuGraphics_UpdateSubPaletteAndSpriteAnimation(void)
{
    s32 m = MenuGraphics_GetSavedSubTilemapVariant();
    u16 *p;
    u32 pos;
    u32 idx;
    u32 c;
    u32 b33;
    Tab t;
    if ((m & 1) == 0 && m != 4) return;
    if (m == 4 && EventScript_GetSavedEventState() != 0x6e) return;
    p = gMenuGraphicsSubTilemapSceneControl.f4;
    if (p == 0) return;
    pos = gMenuGraphicsSubPaletteAnimationStateStorage.pos + gMenuGraphicsSubPaletteAnimationStateStorage.dir;
    gMenuGraphicsSubPaletteAnimationStateStorage.pos = pos;
    if (m == 3) {
        if (pos == 0x20) {
            gMenuGraphicsSubPaletteAnimationStateStorage.dir = -1;
            gMenuGraphicsSubPaletteAnimationStateStorage.pos = 0x1b;
        } else if (pos == 0) {
            gMenuGraphicsSubPaletteAnimationStateStorage.dir = 1;
            gMenuGraphicsSubPaletteAnimationStateStorage.pos = pos + 1;
        }
        idx = (gMenuGraphicsSubPaletteAnimationStateStorage.pos >> 2) << 4;
    } else {
        c = gMenuGraphicsSubTilemapSceneControl.b32;
        if (c < 3) {
            if (pos == 0x18) {
                gMenuGraphicsSubPaletteAnimationStateStorage.dir = -1;
                gMenuGraphicsSubPaletteAnimationStateStorage.pos = 0x14;
            } else if (pos == 0) {
                gMenuGraphicsSubPaletteAnimationStateStorage.dir = 1;
                gMenuGraphicsSubPaletteAnimationStateStorage.pos = 2;
                gMenuGraphicsSubTilemapSceneControl.b32 = c + 1;
            }
        } else if (pos == 0x30) {
            gMenuGraphicsSubPaletteAnimationStateStorage.pos = pos - 1;
        }
        idx = (gMenuGraphicsSubPaletteAnimationStateStorage.pos / 3) << 4;
    }
    TransferQueue_Push(0x1f, 0x1e0, p + idx, 0x20);
    if (gMenuGraphicsSubTilemapSceneControl.f34++ <= 0x14) return;
    if (Graphics_IsScreenFadeComplete(2) == 0) return;
    b33 = gMenuGraphicsSubTilemapSceneControl.b33;
    if (b33 >= 0x6e) return;
    if (m == 3) return;
    t = gMenuGraphicsAnimatedSubSpriteYPositions;
    {
        s32 v = 0x58;
        if ((u32)m > 0x14) v = 0xc8;
        MenuGraphics_DrawSubSprites(-1, gMenuGraphicsSubTilemapSceneSpriteResource.f0c + (b33 / 2 + 5) * 8, v, ((u8 *)&t)[(m - 1) / 2], 0, 1, -1, 1);
    }
    gMenuGraphicsSubTilemapSceneControl.b33++;
    G2x_SetBlendAlpha_(0x4001050, 0, 0x1f, 6, 8);
}
