#ifndef MENU_WIDGET_GRID_NEIGHBOR_H
#define MENU_WIDGET_GRID_NEIGHBOR_H

#include "types.h"

typedef struct {
    s16 deltaX;
    s16 deltaY;
} MenuWidgetGridNeighborOffset;

extern const MenuWidgetGridNeighborOffset gMenuWidgetGridNeighborFirstDeltaX[8];
extern const u8 gMenuWidgetGridNeighborOffsetSuffix[];

#endif
