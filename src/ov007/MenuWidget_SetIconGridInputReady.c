#include "types.h"

typedef struct { s32 f0 : 1; s32 inputReady : 1; } MenuWidgetIconGridInputFlags;
typedef struct { u8 pad[0x9c]; MenuWidgetIconGridInputFlags inputFlags; } MenuWidgetIconGridInputStatePrefixView;

void MenuWidget_SetIconGridInputReady(MenuWidgetIconGridInputStatePrefixView *iconGrid, s32 inputReady)
{
    if (iconGrid == 0 || inputReady == iconGrid->inputFlags.inputReady) {
        return;
    }
    iconGrid->inputFlags.inputReady = inputReady;
}
