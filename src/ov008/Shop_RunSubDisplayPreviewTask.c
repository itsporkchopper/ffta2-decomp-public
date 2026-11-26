#include "types.h"

typedef struct {
    u32 pad[3];
    void (*cb)(u32);
} P;

typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fc;
} G;

typedef struct {
    u8 pad[0x44];
    u32 f44;
    u8 pad2[0x4d - 0x48];
    u8 flag0 : 1;
} S;

extern G gShop;
extern S data_ov008_02139b60;
extern u32 data_ov008_02139c48[];
extern u32 data_ov008_02139c24[];
extern u32 data_ov008_02139bfc[];
extern u32 data_ov008_02139bd8[];
extern u32 data_ov008_02139bb0[];
extern u8 data_ov008_02139c6c[];

extern void MenuGraphics_ResetSubDisplay(void);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern void MenuGraphics_BeginResourceLoad(void *p, u32 a, u32 b);
extern u32 MenuGraphics_FinishResourceLoad(void *p);
extern u32 MenuGraphics_FinishCharacterLoad(void *p);
extern u32 MenuGraphics_FinishTilemapLoad(void *p);
extern u32 MenuGraphics_FinishSpriteLoad(void *p);
extern u32 Mem_AllocByCategory(u32 a, u32 b);
extern void MI_CpuCopy8(u32 dst, u32 src, u32 n);
extern void MenuGraphics_UploadSubBgPalette(void *p);
extern void MenuGraphics_UploadSubBgCharacters(void *p, u32 a);
extern void MenuGraphics_UploadSubBgTilemap(void *p, u32 a);
extern void MenuGraphics_UploadSubObjPalette(void *p);
extern void MenuGraphics_UploadSubObjTextures(void *p);
extern void Shop_AllocateSubBgIconSlots(void);
extern void MenuGraphics_LoadSubResourcePositions(P *p, u32 a, void *b);
extern void Shop_UpdateSubDisplayPreviewScroll(void);
extern void Shop_DrawSubDisplayPreviewSprites(void);
extern void func_ov008_021387d0(void);

void Shop_RunSubDisplayPreviewTask(P *p)
{
    u32 t;
    gShop.f8 = 0;
    gShop.fc = 0;
    MenuGraphics_ResetSubDisplay();
    MI_CpuFill8(data_ov008_02139c48, 0, 0x24);
    data_ov008_02139c48[6] = -1;
    data_ov008_02139c48[7] = 5;
    MI_CpuFill8(data_ov008_02139c24, 0, 0x24);
    data_ov008_02139c24[7] = -1;
    MI_CpuFill8(data_ov008_02139bfc, 0, 0x28);
    data_ov008_02139bfc[7] = -1;
    data_ov008_02139bfc[8] = 5;
    MI_CpuFill8(data_ov008_02139bd8, 0, 0x24);
    data_ov008_02139bd8[6] = -1;
    data_ov008_02139bd8[7] = 5;
    MI_CpuFill8(data_ov008_02139bb0, 0, 0x28);
    data_ov008_02139bb0[7] = -1;
    data_ov008_02139bb0[8] = 5;
    MenuGraphics_BeginResourceLoad(data_ov008_02139c48, 0x45, 2);
    MenuGraphics_BeginResourceLoad(data_ov008_02139c24, 0x46, 2);
    MenuGraphics_BeginResourceLoad(data_ov008_02139bfc, 0x47, 2);
    MenuGraphics_BeginResourceLoad(data_ov008_02139bd8, 0x48, 2);
    MenuGraphics_BeginResourceLoad(data_ov008_02139bb0, 0x49, 2);
    for (;;) {
        if (MenuGraphics_FinishResourceLoad(data_ov008_02139c48) != 0
            && MenuGraphics_FinishCharacterLoad(data_ov008_02139c24) != 0
            && MenuGraphics_FinishTilemapLoad(data_ov008_02139bfc) != 0
            && MenuGraphics_FinishResourceLoad(data_ov008_02139bd8) != 0
            && MenuGraphics_FinishSpriteLoad(data_ov008_02139bb0) != 0) {
            break;
        }
        p->cb(1);
    }
    t = Mem_AllocByCategory(0x80, 0);
    data_ov008_02139b60.f44 = t;
    MI_CpuCopy8(data_ov008_02139bb0[6] + 0x380, t, 0x80);
    MenuGraphics_UploadSubBgPalette(data_ov008_02139c48);
    MenuGraphics_UploadSubBgCharacters(data_ov008_02139c24, 0);
    MenuGraphics_UploadSubBgTilemap(data_ov008_02139bfc, 0);
    MenuGraphics_UploadSubObjPalette(data_ov008_02139bd8);
    MenuGraphics_UploadSubObjTextures(data_ov008_02139bb0);
    Shop_AllocateSubBgIconSlots();
    MenuGraphics_LoadSubResourcePositions(p, 2, data_ov008_02139c6c);
    gShop.fc = 1;
    goto cond;
body:
    Shop_UpdateSubDisplayPreviewScroll();
    if (data_ov008_02139b60.flag0 == 1) {
        data_ov008_02139b60.flag0 = 0;
        Shop_DrawSubDisplayPreviewSprites();
        func_ov008_021387d0();
    }
    p->cb(1);
cond:
    if (gShop.f8 == 0) goto body;
}
