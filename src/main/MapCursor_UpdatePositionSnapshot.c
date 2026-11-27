#include "types.h"
extern u8 data_021298d3, data_021298d5, data_021298d2, data_021298d4;
extern void MapCursor_GetTilePosition(s16 *a, s16 *b, s16 *c);
void MapCursor_UpdatePositionSnapshot(void) {
    s16 a, b, c;
    u8 x = data_021298d3;
    u8 y = data_021298d2;
    data_021298d5 = x;
    data_021298d4 = y;
    MapCursor_GetTilePosition(&a, &b, &c);
    data_021298d3 = a;
    data_021298d2 = c;
}
