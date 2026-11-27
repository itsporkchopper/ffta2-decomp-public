#include "types.h"
typedef struct { u32 pad[6]; u8 *f18; s32 f1c; } S24;
extern struct { u32 pad[3]; u32 fc; u32 f10; s32 f14; } data_02130174;
extern u8 data_02130ed0[], data_02130eac[], data_02130e34[], data_02130e84[];
extern S24 data_02130e5c;
extern S24 data_02130e10;
extern u8 data_02130dc8[], data_02130dec[], data_02130d78[], data_02130da0[];
extern u8 data_0213038c[], data_0213028c[];
extern s32 MenuGraphics_FinishResourceLoad(void *);
extern void MenuGraphics_UploadSubBgPalette(void *);
extern s32 MenuGraphics_FinishCharacterLoad(void *);
extern void MenuGraphics_UploadSubBgCharacters(void *, s32);
extern s32 MenuGraphics_FinishTilemapLoad(void *);
extern void MenuGraphics_UploadSubBgTilemap(void *, s32);
extern void MI_CpuCopy8(void *, void *, s32);
extern void MenuGraphics_ReleaseSubBgTilemap(void *, s32, s32);
extern s32 SubBgChar_AllocTiles(s32, s32);
extern void DC_FlushRange(void *, s32);
extern void GXS_LoadBG1Char(void *, s32, s32);
extern void Mem_FreeThunk(void *);
extern void MenuGraphics_UploadSubObjPalette(void *);
extern s32 MenuGraphics_FinishSpriteLoad(void *);
extern void MenuGraphics_UploadSubObjTextures(void *);
extern s32 MenuGraphics_PollSubResourcePositionLoad(void);
s32 MenuGraphics_FinishAndUploadSharedResources(void)
{
    s32 r = 1;
    if (data_02130174.fc == 0) return 0;
    if (MenuGraphics_FinishResourceLoad(data_02130ed0) == 0) r = 0;
    else MenuGraphics_UploadSubBgPalette(data_02130ed0);
    if (MenuGraphics_FinishCharacterLoad(data_02130eac) == 0) r = 0;
    else MenuGraphics_UploadSubBgCharacters(data_02130eac, 0);
    if (data_02130174.f14 != 0xc && data_02130174.f14 != 0xd) {
        if (MenuGraphics_FinishTilemapLoad(data_02130e34) == 0) r = 0;
        else MenuGraphics_UploadSubBgTilemap(data_02130e34, 0);
        if (MenuGraphics_FinishTilemapLoad(data_02130e84) == 0) r = 0;
    } else {
        if (MenuGraphics_FinishTilemapLoad(data_02130e84) == 0) r = 0;
        else MenuGraphics_UploadSubBgTilemap(data_02130e84, 0);
    }
    if (MenuGraphics_FinishTilemapLoad(&data_02130e5c) != 0) {
        if (data_02130e5c.f18 != 0) {
            MI_CpuCopy8(data_02130e5c.f18, data_0213038c, 0x180);
            MI_CpuCopy8(data_02130e5c.f18 + 0x1c0, data_0213028c, 0x100);
            MenuGraphics_ReleaseSubBgTilemap(&data_02130e5c, 0, 0);
        }
    } else {
        r = 0;
    }
    if (MenuGraphics_FinishCharacterLoad(&data_02130e10) != 0) {
        if (data_02130e10.f1c == -1) {
            data_02130e10.f1c = SubBgChar_AllocTiles(1, 0x14);
            DC_FlushRange(data_02130e10.f18 + 0x2000, 0x280);
            GXS_LoadBG1Char(data_02130e10.f18 + 0x2000, data_02130e10.f1c << 5, 0x280);
            Mem_FreeThunk(data_02130e10.f18);
            data_02130e10.f18 = 0;
        }
    } else {
        r = 0;
    }
    if (data_02130174.f14 != 0xc && data_02130174.f14 != 0xd) {
        if (MenuGraphics_FinishResourceLoad(data_02130dc8) == 0) r = 0;
        else MenuGraphics_UploadSubObjPalette(data_02130dc8);
        if (MenuGraphics_FinishResourceLoad(data_02130dec) == 0) r = 0;
    } else {
        if (MenuGraphics_FinishResourceLoad(data_02130dec) == 0) r = 0;
        else MenuGraphics_UploadSubObjPalette(data_02130dec);
        if (data_02130174.f14 == 0xc) {
            if (MenuGraphics_FinishResourceLoad(data_02130dc8) == 0) r = 0;
        }
    }
    if (data_02130174.f14 != 0xc && data_02130174.f14 != 0xd) {
        if (MenuGraphics_FinishSpriteLoad(data_02130d78) == 0) r = 0;
        else MenuGraphics_UploadSubObjTextures(data_02130d78);
        if (MenuGraphics_FinishSpriteLoad(data_02130da0) == 0) r = 0;
    } else {
        if (MenuGraphics_FinishSpriteLoad(data_02130da0) == 0) r = 0;
        else MenuGraphics_UploadSubObjTextures(data_02130da0);
        if (data_02130174.f14 == 0xc) {
            if (MenuGraphics_FinishSpriteLoad(data_02130d78) == 0) r = 0;
        }
    }
    if (MenuGraphics_PollSubResourcePositionLoad() == 0) r = 0;
    return r;
}
