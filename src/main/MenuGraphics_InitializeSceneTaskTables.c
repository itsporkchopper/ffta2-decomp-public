#include "types.h"

typedef struct {
    s32 f0;
    void *f4;
    void *f8;
    s32 fc;
    s16 f10;
    s16 f12;
} E14;

extern E14 gMenuGraphicsSceneTaskDescriptors[];
extern s32 gMenuGraphicsSceneTaskDescriptorIndices[];
extern void MI_CpuFill8(void *, s32, s32);
extern void MenuGraphics_RunSubScreenMenuTask(void);
extern void MenuGraphics_ClearSceneTaskTextObjects(void);
extern void MenuGraphics_RunSubTilemapSceneTask(void);
extern void MenuGraphics_ReleaseSubTilemapSceneResources(void);
extern void ItemInfo_RunUnitViewTask(void);
extern void ItemInfo_StopUnitView(void);

void MenuGraphics_InitializeSceneTaskTables(void)
{
    s32 i;
    s32 z;
    MI_CpuFill8(gMenuGraphicsSceneTaskDescriptors, 0, 0xa0);
    gMenuGraphicsSceneTaskDescriptors[3].f0 = 3;
    gMenuGraphicsSceneTaskDescriptors[3].f4 = MenuGraphics_RunSubScreenMenuTask;
    gMenuGraphicsSceneTaskDescriptors[3].f8 = MenuGraphics_ClearSceneTaskTextObjects;
    gMenuGraphicsSceneTaskDescriptors[3].fc = 0x1000;
    gMenuGraphicsSceneTaskDescriptors[3].f10 = 0xaf;
    gMenuGraphicsSceneTaskDescriptors[1].f0 = 3;
    gMenuGraphicsSceneTaskDescriptors[1].f4 = MenuGraphics_RunSubTilemapSceneTask;
    gMenuGraphicsSceneTaskDescriptors[1].f8 = MenuGraphics_ReleaseSubTilemapSceneResources;
    gMenuGraphicsSceneTaskDescriptors[1].fc = 0x1000;
    gMenuGraphicsSceneTaskDescriptors[1].f10 = 0xbc;
    gMenuGraphicsSceneTaskDescriptors[7].f0 = 3;
    gMenuGraphicsSceneTaskDescriptors[7].f4 = ItemInfo_RunUnitViewTask;
    gMenuGraphicsSceneTaskDescriptors[7].f8 = ItemInfo_StopUnitView;
    gMenuGraphicsSceneTaskDescriptors[7].fc = 0x1000;
    gMenuGraphicsSceneTaskDescriptors[7].f10 = 0xbc;
    z = i = 0;
    goto cond;
body:
    gMenuGraphicsSceneTaskDescriptorIndices[i] = z;
    i++;
cond:
    if (i < 0x15) goto body;
    gMenuGraphicsSceneTaskDescriptorIndices[3] = 7;
    gMenuGraphicsSceneTaskDescriptorIndices[4] = 3;
    gMenuGraphicsSceneTaskDescriptorIndices[5] = 5;
    gMenuGraphicsSceneTaskDescriptorIndices[6] = 3;
    gMenuGraphicsSceneTaskDescriptorIndices[0xb] = 1;
    gMenuGraphicsSceneTaskDescriptorIndices[0xd] = 4;
    gMenuGraphicsSceneTaskDescriptorIndices[0xe] = 3;
    gMenuGraphicsSceneTaskDescriptorIndices[0xf] = 3;
    gMenuGraphicsSceneTaskDescriptorIndices[0x10] = 3;
    gMenuGraphicsSceneTaskDescriptorIndices[0x11] = 3;
}
