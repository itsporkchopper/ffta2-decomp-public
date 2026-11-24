#include "types.h"
typedef struct { u8 pad[0xc]; u32 f; } G;
typedef struct { u8 pad[0x1c + 0x100]; s16 a, b; } Q;
extern G *gMapControl;
void MapView_SetPosition(u8 *o, s32 x, s32 y){
    u32 cx;
    u32 cy;
    if (*(s16 *)(o + 0x20) != x || *(s16 *)(o + 0x22) != y) {
        *(s16 *)(o + 0x20) = x;
        *(s16 *)(o + 0x22) = y;
        gMapControl->f |= 0x80;
    }
    cx = x + 0x80;
    cy = y + 0x60;
    ((Q *)o)->a = cx - 0x200;
    ((Q *)o)->b = cy - 0x100;
}
