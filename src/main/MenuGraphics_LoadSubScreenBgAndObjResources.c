#include "types.h"

typedef struct {
    u8 pad[0xc];
    void (*f0c)(s32);
} O;

typedef struct {
    u8 pad[0x18];
    u8 *f18;
} C;

extern u32 data_02131a7c[];
extern u32 data_02131a58[];
extern C data_02131a30;
extern u32 data_02131a08[];
extern u32 data_021319e4[];
extern u32 gMenuGraphicsSubScreenMenuSpriteResource[];
/* two 22-entry rows each, 0x2c bytes apart */
extern u16 data_0213195c[];
extern u16 data_02131904[];
extern u8 data_02131aa0[];

extern void MI_CpuFill8(void *p, s32 v, u32 n);
extern void MenuGraphics_BeginResourceLoad(void *p, s32 a, s32 b);
extern s32 MenuGraphics_FinishResourceLoad(void *p);
extern s32 MenuGraphics_FinishCharacterLoad(void *p);
extern s32 MenuGraphics_FinishTilemapLoad(void *p);
extern s32 MenuGraphics_FinishSpriteLoad(void *p);
extern void MI_CpuCopy8(void *src, void *dst, u32 n);
extern s32 SaveData_GetByteVariable(s32 a);
extern u8 *SaveData_GetMainBlock(void);
extern void MenuGraphics_ApplySubBgTilemapVariant(void *o, s32 f);
extern void MenuGraphics_UploadSubBgPalette(void *p);
extern void MenuGraphics_UploadSubBgCharacters(void *p, s32 a);
extern void MenuGraphics_UploadSubBgTilemap(void *p, s32 a);
extern void MenuGraphics_UploadSubObjPalette(void *p);
extern void MenuGraphics_UploadSubObjTextures(void *p);
extern void MenuGraphics_LoadSubResourcePositions(void *o, s32 a, void *b);

void MenuGraphics_LoadSubScreenBgAndObjResources(O *o)
{
    s32 m1;
    s32 i;

    MI_CpuFill8(data_02131a7c, 0, 0x24);
    data_02131a7c[6] = -1;
    data_02131a7c[7] = 5;
    MI_CpuFill8(data_02131a58, 0, 0x24);
    m1 = -1;
    data_02131a58[7] = m1;
    MI_CpuFill8(&data_02131a30, 0, 0x28);
    ((u32 *)&data_02131a30)[7] = m1;
    ((u32 *)&data_02131a30)[8] = 5;
    MI_CpuFill8(data_02131a08, 0, 0x28);
    data_02131a08[7] = m1;
    data_02131a08[8] = 5;
    MI_CpuFill8(data_021319e4, 0, 0x24);
    data_021319e4[6] = m1;
    data_021319e4[7] = 5;
    MI_CpuFill8(gMenuGraphicsSubScreenMenuSpriteResource, 0, 0x28);
    gMenuGraphicsSubScreenMenuSpriteResource[7] = m1;
    gMenuGraphicsSubScreenMenuSpriteResource[8] = 5;

    MenuGraphics_BeginResourceLoad(data_02131a7c, 0xb, 2);
    MenuGraphics_BeginResourceLoad(data_02131a58, 0xc, 0);
    MenuGraphics_BeginResourceLoad(&data_02131a30, 0xd, 2);
    MenuGraphics_BeginResourceLoad(data_02131a08, 0xe, 2);
    MenuGraphics_BeginResourceLoad(data_021319e4, 0xf, 2);
    MenuGraphics_BeginResourceLoad(gMenuGraphicsSubScreenMenuSpriteResource, 0x10, 0);

    for (;;) {
        o->f0c(1);
        if (MenuGraphics_FinishResourceLoad(data_02131a7c) == 0) continue;
        if (MenuGraphics_FinishCharacterLoad(data_02131a58) == 0) continue;
        if (MenuGraphics_FinishTilemapLoad(&data_02131a30) == 0) continue;
        if (MenuGraphics_FinishTilemapLoad(data_02131a08) == 0) continue;
        if (MenuGraphics_FinishResourceLoad(data_021319e4) == 0) continue;
        if (MenuGraphics_FinishSpriteLoad(gMenuGraphicsSubScreenMenuSpriteResource) == 0) continue;
        break;
    }

    MI_CpuCopy8(data_02131a30.f18 + 0x188 + 0x400, data_0213195c, 0x2c);
    MI_CpuCopy8(data_02131a30.f18 + 0x1c8 + 0x400, data_0213195c + 22, 0x2c);
    MI_CpuCopy8(data_02131a30.f18 + 0x188 + 0x400, data_02131904, 0x2c);
    MI_CpuCopy8(data_02131a30.f18 + 0x1c8 + 0x400, data_02131904 + 22, 0x2c);

    {
        i = 0;
        goto lcond;
    lbody:
        data_02131904[i] = (data_02131904[i] & 0xfff) + 0x3f | 0x2000;
        ((u16 *)((u8 *)data_02131904 + 0x2c))[i] = (((u16 *)((u8 *)data_02131904 + 0x2c))[i] & 0xfff) + 0x3f | 0x2000;
        data_0213195c[i] = (data_0213195c[i] & 0xfff) + 0x7f | 0x2000;
        ((u16 *)((u8 *)data_0213195c + 0x2c))[i] = (((u16 *)((u8 *)data_0213195c + 0x2c))[i] & 0xfff) + 0x7f | 0x2000;
        i++;
    lcond:
        if (i < 0x16) goto lbody;
    }

    if (SaveData_GetByteVariable(0xc3) != 0) {
        s32 f;
        if ((((u32)(SaveData_GetMainBlock() + 0x2000)[0xa8d] << 28) >> 31) != 1) {
            f = 1;
        } else {
            f = 0;
        }
        MenuGraphics_ApplySubBgTilemapVariant(data_02131a30.f18, f);
    }

    MenuGraphics_UploadSubBgPalette(data_02131a7c);
    MenuGraphics_UploadSubBgCharacters(data_02131a58, 0);
    MenuGraphics_UploadSubBgTilemap(&data_02131a30, 0);
    MenuGraphics_UploadSubBgTilemap(data_02131a08, 2);
    MenuGraphics_UploadSubObjPalette(data_021319e4);
    MenuGraphics_UploadSubObjTextures(gMenuGraphicsSubScreenMenuSpriteResource);
    MenuGraphics_LoadSubResourcePositions(o, 0, data_02131aa0);
}
