#include "types.h"
#pragma opt_strength_reduction off
#pragma opt_lifetimes off

typedef struct { u32 w[10]; } W;
typedef struct { u8 pad[0xc]; void (*fn)(u32 a); } O;
typedef struct { u8 pad[0xc]; u32 fc; u8 pad2[0x2c]; u32 f3c; } G6;

extern W data_02132ba0;
extern W data_02132b7c;
extern W data_02132b2c;
extern W data_02132b54;
extern W data_02132ae0;
extern W data_02132abc;
extern W data_02132b08;
extern u8 data_0213279c[];
extern u8 data_021327b8[];
extern u8 data_021327bc[];
extern u8 data_021327b4[];
extern u32 gItemInfoStatTilemapPointers[];
extern u8 data_02132d50[];
extern u8 data_02132c14[];
extern G6 gItemInfoState;

extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern void MI_CpuCopy8(void *a, void *b, u32 n);
extern void MenuGraphics_BeginResourceLoad(void *p, u32 a, u32 b);
extern BOOL MenuGraphics_FinishResourceLoad(void *p);
extern BOOL MenuGraphics_FinishCharacterLoad(void *p);
extern BOOL MenuGraphics_FinishTilemapLoad(void *p);
extern BOOL MenuGraphics_FinishSpriteLoad(void *p);
extern void MenuGraphics_UploadSubBgPalette(void *p);
extern void MenuGraphics_UploadSubObjPalette(void *p);
extern void MenuGraphics_UploadSubBgCharacters(void *p, u32 a);
extern void MenuGraphics_UploadSubBgTilemap(void *p, u32 a);
extern void MenuGraphics_UploadSubObjTextures(void *p);
extern void MenuGraphics_ReleaseSubBgTilemap(void *p, u32 a, u32 b);
extern u32 G2S_GetBG2ScrPtr(void);
extern u32 ResourceHeap_Alloc(u32 a, u32 b);
extern void ItemInfo_AllocateItemIconTiles(void);
extern void MenuGraphics_LoadSubResourcePositions(void *o, u32 a, void *b);

void ItemInfo_LoadViewGraphics(u32 sel, O *o)
{
    s32 i;
    s32 m;
    u32 base;
    u32 off;
    u8 *e;

    MI_CpuFill8(&data_02132ba0, 0, 0x24);
    data_02132ba0.w[6] = -1;
    data_02132ba0.w[7] = 5;
    MenuGraphics_BeginResourceLoad(&data_02132ba0, 0x25, 2);

    MI_CpuFill8(&data_02132b7c, 0, 0x24);
    data_02132b7c.w[7] = -1;
    data_02132b7c.w[8] |= 2;
    MenuGraphics_BeginResourceLoad(&data_02132b7c, 0x26, 0);

    MI_CpuFill8(&data_02132b2c, 0, 0x28);
    data_02132b2c.w[7] = -1;
    data_02132b2c.w[8] = 5;

    MI_CpuFill8(&data_02132b54, 0, 0x28);
    *(u32 *)((u8 *)&data_02132b2c + 0x44) = -1;
    *(u32 *)((u8 *)&data_02132b2c + 0x48) = 5;
    switch (sel) {
    case 0:
        MenuGraphics_BeginResourceLoad(&data_02132b2c, 0x27, 2);
        MenuGraphics_BeginResourceLoad(&data_02132b54, 0x28, 2);
        break;
    case 1:
        MenuGraphics_BeginResourceLoad(&data_02132b2c, 0x27, 2);
        MenuGraphics_BeginResourceLoad(&data_02132b54, 0x29, 2);
        break;
    }
    for (;;) {
        o->fn(1);
        if (MenuGraphics_FinishResourceLoad(&data_02132ba0) == 0) continue;
        if (MenuGraphics_FinishCharacterLoad(&data_02132b7c) == 0) continue;
        if (MenuGraphics_FinishTilemapLoad(&data_02132b2c) == 0) continue;
        if (MenuGraphics_FinishTilemapLoad(&data_02132b54) == 0) continue;
        break;
    }
    MenuGraphics_UploadSubBgPalette(&data_02132ba0);
    MenuGraphics_UploadSubBgCharacters(&data_02132b7c, 0);
    MenuGraphics_UploadSubBgTilemap(&data_02132b2c, 0);
    MenuGraphics_UploadSubBgTilemap(&data_02132b54, 2);

    MI_CpuFill8(&data_02132ae0, 0, 0x28);
    data_02132ae0.w[7] = -1;
    data_02132ae0.w[8] = 5;
    MenuGraphics_BeginResourceLoad(&data_02132ae0, 0x2b, 2);

    MI_CpuFill8(&data_02132abc, 0, 0x24);
    data_02132abc.w[7] = -1;
    data_02132abc.w[8] |= 2;
    MenuGraphics_BeginResourceLoad(&data_02132abc, 0x40, 0);

    MI_CpuFill8(&data_02132b08, 0, 0x24);
    data_02132b08.w[6] = -1;
    data_02132b08.w[7] = 5;
    MenuGraphics_BeginResourceLoad(&data_02132b08, 0x2a, 2);

    for (;;) {
        o->fn(1);
        if (MenuGraphics_FinishSpriteLoad(&data_02132ae0) == 0) continue;
        if (MenuGraphics_FinishResourceLoad(&data_02132b08) == 0) continue;
        if (MenuGraphics_FinishCharacterLoad(&data_02132abc) == 0) continue;
        break;
    }
    MI_CpuCopy8((u8 *)data_02132ae0.w[6] + 0x2d00, data_02132d50, 0x100);
    MenuGraphics_UploadSubObjPalette(&data_02132b08);
    MenuGraphics_UploadSubObjTextures(&data_02132ae0);
    gItemInfoState.fc = data_02132abc.w[6];
    data_02132abc.w[6] = 0;

    if (sel == 0) {
        i = 0;
        goto c1;
b1:
        off = i * 0x28;
        e = data_0213279c + off;
        MI_CpuFill8(e, 0, 0x28);
        *(volatile u32 *)(data_021327b8 + off) = -1;
        *(volatile u32 *)(data_021327bc + off) = 5;
        *(volatile u32 *)(data_0213279c + off + 0x24) |= 2;
        MenuGraphics_BeginResourceLoad(e, i + 0x2c, 0);
        i++;
c1:
        if (i < 0x14) goto b1;
        do {
            o->fn(1);
            i = 0;
            goto c2;
b2:
            if (MenuGraphics_FinishTilemapLoad(data_0213279c + i * 0x28) == 0) goto d2;
            i++;
c2:
            if (i < 0x14) goto b2;
d2:
            ;
        } while (i != 0x14);
        i = 0;
        goto c3;
b3:
        if (i == 0) base = G2S_GetBG2ScrPtr();
        else base = *(u32 *)(data_021327b4 + (i - 1) * 0x28);
        gItemInfoStatTilemapPointers[i] = ResourceHeap_Alloc(4, 0x68);
        m = 0;
        goto c4;
b4:
        MI_CpuCopy8((u8 *)base + ((m + 9) * 0x20 + 0xc) * 2, (u8 *)gItemInfoStatTilemapPointers[i] + m * 8, 8);
        m++;
c4:
        if (m < 0xd) goto b4;
        if (i > 0) MenuGraphics_ReleaseSubBgTilemap(data_0213279c + (i - 1) * 0x28, 2, 0);
        i++;
c3:
        if (i < 0x15) goto b3;
    }
    ItemInfo_AllocateItemIconTiles();
    MenuGraphics_LoadSubResourcePositions(o, 1, data_02132c14);
    gItemInfoState.f3c = 1;
}
