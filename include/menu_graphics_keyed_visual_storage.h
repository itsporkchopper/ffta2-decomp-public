#ifndef MENU_GRAPHICS_KEYED_VISUAL_STORAGE_H
#define MENU_GRAPHICS_KEYED_VISUAL_STORAGE_H

#include "types.h"

typedef struct {
    void *archiveIndex;
    s32 archiveIndexAuxiliaryState;
    void *head;
} MenuGraphicsKeyedVisualStorage;

extern MenuGraphicsKeyedVisualStorage gMenuGraphicsIconAnimationIndexStorage;
extern void *gMenuGraphicsKeyedVisualListHead;

#endif
