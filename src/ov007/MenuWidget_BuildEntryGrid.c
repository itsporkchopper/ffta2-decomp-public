#include "types.h"

typedef struct MenuWidgetEntryGridCell { u16 entryId; u8 neighborMask; u8 displayCode : 4; u8 b4 : 1; u8 b5 : 1; u8 b6 : 1; } MenuWidgetEntryGridCell;

extern void MI_CpuFill8(void *destination, u32 fillValue, u32 byteCount);
extern void MenuWidget_PopulateEntryGridCell(u8 *grid, u32 entryId);
extern s32 MenuWidget_GetEntryGridOrder(u32 entryId);
extern u8 gMenuWidgetGridNeighborFirstDeltaX[];
extern u8 gMenuWidgetGridNeighborOffsetSuffix[];

#pragma opt_strength_reduction off
#pragma opt_propagation off
#pragma opt_lifetimes off
void MenuWidget_BuildEntryGrid(u8 *grid)
{
    s32 cellByteOffset;
    s32 scanIndex;
    MenuWidgetEntryGridCell *cell;
    s32 column;
    s32 row;
    MenuWidgetEntryGridCell *cells;
    s32 neighborColumn;
    s32 neighborRow;
    u8 *cellBytes;
    s32 rowBaseIndex;
    s32 minimumMetric, maximumMetric, minimumMetricCellIndex, maximumMetricCellIndex;
    s32 cellIndex;
    scanIndex = 0;
    cells = (MenuWidgetEntryGridCell *)(grid + 0x88);
    goto c1;
b1:
    cell = &cells[scanIndex];
    cellByteOffset = scanIndex << 2;
    MI_CpuFill8(cell, 0, 4);
    *(u16 *)((u8 *)cells + cellByteOffset) = 0xffff;
    cell->displayCode = 0xb;
    scanIndex++;
c1:
    if (scanIndex < 400) goto b1;
    minimumMetric = 0x200;
    maximumMetric = -1;
    scanIndex = 0;
    goto c2;
b2:
    MenuWidget_PopulateEntryGridCell(grid, (u16)scanIndex);
    scanIndex++;
c2:
    if (scanIndex < 0x200) goto b2;
    row = 0;
    goto c3;
b3:
    rowBaseIndex = row * 20;
    cellBytes = grid + 0x88;
    column = 0;
    goto c4;
b4:
    cellBytes = grid + 0x88;
    cellIndex = column + rowBaseIndex;
    cell = (MenuWidgetEntryGridCell *)(cellBytes + cellIndex * 4);
    if (*(u16 *)(cellBytes + cellIndex * 4) == 0xffff) {
        goto n4;
    }
    if (cell->b5 == 0) {
        scanIndex = 0;
        goto c5;
b5:
        if (cell->neighborMask & (1 << scanIndex)) {
            neighborColumn = column + *(s16 *)(gMenuWidgetGridNeighborFirstDeltaX + scanIndex * 4);
            neighborRow = row + *(s16 *)(gMenuWidgetGridNeighborOffsetSuffix + scanIndex * 4);
            if (neighborColumn < 0 || neighborColumn >= 20) {
                cell->neighborMask &= ~(1 << scanIndex);
            } else if (neighborRow < 0 || neighborRow >= 20) {
                cell->neighborMask &= ~(1 << scanIndex);
            } else if (((MenuWidgetEntryGridCell *)(grid + 0x88 + (neighborRow * 20 + neighborColumn) * 4))->b5 == 0) {
                cell->neighborMask &= ~(1 << scanIndex);
            }
        }
        scanIndex++;
c5:
        if (scanIndex < 8) goto b5;
    }
    if (cell->b4) {
        s32 entryMetric = MenuWidget_GetEntryGridOrder(cell->entryId);
        if (entryMetric < minimumMetric) {
            minimumMetric = entryMetric;
            minimumMetricCellIndex = cellIndex;
        }
        if (entryMetric > maximumMetric) {
            maximumMetric = entryMetric;
            maximumMetricCellIndex = cellIndex;
        }
    } else {
        cell->entryId = 0xffff;
        cell->displayCode = 0xb;
    }
n4:
    column++;
c4:
    if (column < 20) goto b4;
    row++;
c3:
    if (row < 20) goto b3;
    *(u16 *)(grid + 0x6c8) = minimumMetricCellIndex;
    *(u16 *)(grid + 0x6ca) = maximumMetricCellIndex;
}
#pragma opt_propagation reset
#pragma opt_strength_reduction reset
