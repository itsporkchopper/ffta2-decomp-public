#include "types.h"

typedef struct {
    u8 pad0[0x94];
    u8 h94[4];
    u32 a98;
    u32 a9c;
    u32 aa0;
    u32 aa4;
    s32 aa8;
    s32 aac;
    s32 ab0;
    s32 ab4;
    s32 ab8;
    s32 abc;
    s32 n : 4;
    u32 f4 : 1;
    u32 f5 : 1;
    u32 f6 : 1;
} S;

extern S data_0212903c[];

extern s32 Mem_AllocFromHeap(u32, s32, u32, u32);

s32 Mem_AllocHeap5Tail(s32 size)
{
    if (size < 0) {
        size = -size;
    }
    return Mem_AllocFromHeap(5, size, 4, 0);
}
