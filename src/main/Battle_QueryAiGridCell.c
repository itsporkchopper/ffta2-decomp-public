#include "types.h"
extern u8 *Battle_GetAiGridCellRecord(u32 o, u32 x, u32 y);
u32 Battle_QueryAiGridCell(u32 o, u32 k, u32 x, u32 y)
{
    u8 *a;
    switch (k) {
    case 0:
        return Battle_GetAiGridCellRecord(o, x, y)[0];
    case 1:
        return Battle_GetAiGridCellRecord(o, x, y)[1];
    case 2:
        a = Battle_GetAiGridCellRecord(o, x, y);
        return a[1] - Battle_GetAiGridCellRecord(o, x, y)[0];
    case 3:
        return Battle_GetAiGridCellRecord(o, x, y)[2];
    }
    return 0;
}
