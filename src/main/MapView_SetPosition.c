#include "types.h"
typedef struct { u8 pad[0xc]; u32 flags; } MapControlFlagsView;
typedef struct { u8 pad[0x1c + 0x100]; s16 a, b; } Q;
extern MapControlFlagsView *gMapControl;
void MapView_SetPosition(u8 *mapContext, s32 x, s32 y){
    u32 cx;
    u32 cy;
    if (*(s16 *)(mapContext + 0x20) != x || *(s16 *)(mapContext + 0x22) != y) {
        *(s16 *)(mapContext + 0x20) = x;
        *(s16 *)(mapContext + 0x22) = y;
        gMapControl->flags |= 0x80;
    }
    cx = x + 0x80;
    cy = y + 0x60;
    ((Q *)mapContext)->a = cx - 0x200;
    ((Q *)mapContext)->b = cy - 0x100;
}
