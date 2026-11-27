#include "types.h"

typedef struct {
    u8 pad[0x1c];
    s32 f1c;
    s32 f20;
    u8 pad2[4];
} E;

extern E data_021322cc[];
extern E data_0213231c[];
extern E data_02132344[];
extern s32 data_02132240;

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
    MI_CpuFill8(data_021322cc, 0, 0x28);
    data_021322cc[0].f1c = -1;
    data_021322cc[0].f20 = 5;
    MI_CpuFill8(data_0213231c, 0, 0x28);
    data_021322cc[2].f1c = -1;
    data_021322cc[2].f20 = 5;
    MI_CpuFill8(data_02132344, 0, 0x28);
    data_021322cc[3].f1c = -1;
    data_021322cc[3].f20 = 5;
    if (MenuGraphics_GetSavedSubTilemapVariant() == 0) {
        MenuGraphics_BeginResourceLoad(data_021322cc, 0x15, 2);
        ((volatile R *)0x4001000)->f = 1;
    } else {
        MenuGraphics_BeginResourceLoad(data_021322cc, 0x16, 2);
        ((volatile R *)0x4001000)->f = 0x1f;
    }
    MenuGraphics_BeginResourceLoad(data_0213231c, 0x21, 2);
    MenuGraphics_BeginResourceLoad(data_02132344, 0x22, 2);
w1:
    if (MenuGraphics_FinishTilemapLoad(data_021322cc) == 0 || MenuGraphics_FinishTilemapLoad(data_0213231c) == 0 || MenuGraphics_FinishTilemapLoad(data_02132344) == 0) {
        w->cb(1);
        goto w1;
    }
    MenuGraphics_UpdateSubTilemapSectionMasks();
    MenuGraphics_QueueSubBgTilemap(data_021322cc, 0);
    MenuGraphics_QueueSubBgTilemap(data_0213231c, 2);
    MenuGraphics_QueueSubBgTilemap(data_02132344, 3);
w2:
    if (MenuGraphics_PollTilemapTransfer(data_021322cc) == 0 || MenuGraphics_PollTilemapTransfer(data_0213231c) == 0 || MenuGraphics_PollTilemapTransfer(data_02132344) == 0) {
        w->cb(1);
        goto w2;
    }
    data_02132240 = 1;
}
