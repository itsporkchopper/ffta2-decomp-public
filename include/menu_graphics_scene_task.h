#ifndef FFTA2_MENU_GRAPHICS_SCENE_TASK_H
#define FFTA2_MENU_GRAPHICS_SCENE_TASK_H

#include "menu_graphics_task_yield_context.h"
#include "task.h"

typedef struct {
    u32 heapId;
    void (*entryPoint)(MenuGraphicsTaskYieldContextPrefix *task);
    void (*release)(void);
    s32 stackByteCount;
    s16 taskId;
    u16 unknown;
} MenuGraphicsSceneTaskDescriptor;
SYSTEM_DATA_ASSERT_SIZE(MenuGraphicsSceneTaskDescriptor, 0x14);

extern MenuGraphicsSceneTaskDescriptor gMenuGraphicsSceneTaskDescriptors[8];
extern s32 gMenuGraphicsSceneTaskDescriptorIndices[0x15];
extern TaskRecord *gMenuGraphicsSceneTaskHandle;
extern u32 gMenuGraphicsSceneTaskIndex;
extern s32 gMenuGraphicsSceneTaskRestartPending;

void MenuGraphics_RunSceneTaskDispatcher(MenuGraphicsTaskYieldContextPrefix *task);
void MenuGraphics_RunSubScreenMenuTask(MenuGraphicsTaskYieldContextPrefix *task);
void MenuGraphics_RunSubTilemapSceneTask(MenuGraphicsTaskYieldContextPrefix *task);
void ItemInfo_RunUnitViewTask(MenuGraphicsTaskYieldContextPrefix *task);

#endif
