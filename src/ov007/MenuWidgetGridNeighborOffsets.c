#include "menu_widget_grid_neighbor.h"

// linker-alias: gMenuWidgetGridNeighborOffsetSuffix gMenuWidgetGridNeighborFirstDeltaX 2 .rodata
const MenuWidgetGridNeighborOffset gMenuWidgetGridNeighborFirstDeltaX[8] = {
    { 1, 0 },
    { 1, -1 },
    { 0, -1 },
    { -1, -1 },
    { -1, 0 },
    { -1, 1 },
    { 0, 1 },
    { 1, 1 },
};
