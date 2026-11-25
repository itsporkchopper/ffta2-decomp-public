#include "types.h"

extern u8 *gWorldMap;
extern const s8 gWorldMapAreaPointIndices[];
extern s32 func_020918b4(void);
extern s32 func_020cad30(s32 a);
extern void func_0204d684(u16 a, void *b);
extern u16 func_0204c7f0(void *a);

#pragma opt_propagation off
void WorldMap_CreateCursorAreaLabel(void)
{
    u8 buf[0x160];
    u8 *g;
    u8 *d;
    s32 id;
    s32 k;
    s32 k4;
    u8 *a;
    s16 *e;
    if (*(s16 *)(gWorldMap + 0x837c) != -1) return;
    if (func_020918b4() != 0) return;
    if (func_020cad30(*(s16 *)(gWorldMap + 0x100)) == 0) return;
    g = gWorldMap;
    d = *(u8 **)(g + 0xd8);
    id = *(s16 *)(g + 0x100);
    k = gWorldMapAreaPointIndices[id];
    a = d + 8;
    k4 = k * 4;
    e = (s16 *)(a + k * 4);
    func_0204d684((s16)(id + 0xfa0), buf);
    *(s16 *)(buf + 0) = 0;
    *(s16 *)(buf + 2) = 0;
    *(s32 *)(buf + 0x154) = 1;
    *(u16 *)(gWorldMap + 0x837c) = func_0204c7f0(buf);
    *(s32 *)(gWorldMap + 0x8380) = *(s16 *)(a + k4);
    *(s32 *)(gWorldMap + 0x8384) = e[1];
}
