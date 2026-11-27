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

extern S gSndPlayers[];

extern s32 Mem_GetLargestAllocatableSize(u32);
extern u32 Mem_AllocFromHeap(u32, s32, u32, u32);
extern void Mem_Free(u32);

void Mem_AllocateAndFreeLargestBlock(u32 a)
{
    s32 n = Mem_GetLargestAllocatableSize(a);
    if (n == 0) {
        return;
    }
    if (n < 0) {
        n = -n;
    }
    Mem_Free(Mem_AllocFromHeap(a, n, 4, 0));
}
