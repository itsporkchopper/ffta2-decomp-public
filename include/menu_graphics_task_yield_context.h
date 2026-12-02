#ifndef FFTA2_MENU_GRAPHICS_TASK_YIELD_CONTEXT_H
#define FFTA2_MENU_GRAPHICS_TASK_YIELD_CONTEXT_H

#include "assert_size.h"
#include "types.h"

typedef struct {
    u8 pad[0xc];
    void (*yieldToScheduler)(s32);
} MenuGraphicsTaskYieldContextPrefix;
SYSTEM_DATA_ASSERT_SIZE(MenuGraphicsTaskYieldContextPrefix, 0x10);

void MenuGraphics_RunMirroredUnitPreviewSequence(MenuGraphicsTaskYieldContextPrefix *taskContext);
void MenuGraphics_RunUnitPreviewPresentationTask(MenuGraphicsTaskYieldContextPrefix *taskContext);

#endif
