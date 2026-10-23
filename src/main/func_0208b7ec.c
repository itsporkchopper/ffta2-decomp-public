#include "types.h"
typedef struct { u8 pad[0xc]; u32 f; } G;
typedef struct { u8 pad[0x1c + 0x100]; s16 a, b; } Q;
extern G *data_0212eea8;
void func_0208b7ec(u8 *o, s32 x, s32 y){
    if (*(s16 *)(o + 0x20) != x || *(s16 *)(o + 0x22) != y) {
        *(s16 *)(o + 0x20) = x;
        *(s16 *)(o + 0x22) = y;
        data_0212eea8->f |= 0x80;
    }
    x += 0x80; y += 0x60;
    ((Q *)o)->a = x - 0x200;
    ((Q *)o)->b = y - 0x100;
}
