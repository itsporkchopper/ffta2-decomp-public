#include "types.h"
extern BOOL Map_IsTileAllowedForCursorBounds(u32, u32);
void Map_FindInitialCursorTile(u8 *o)
{
    u8 i = 0;
    u8 k;
    u8 j;
    o[0] = 0;
    o[1] = 0;
    goto cond;
body:
    j = i;
    for (;;) {
        k = i - j;
        if (Map_IsTileAllowedForCursorBounds(k, j) != 0) {
            o[0] = k;
            o[1] = j;
            return;
        }
        if (j == 0) break;
        j--;
    }
    i++;
cond:
    if (i < 0x3e) goto body;
}
