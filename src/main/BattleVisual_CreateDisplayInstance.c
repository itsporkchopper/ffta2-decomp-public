#include "types.h"
typedef struct { u32 f0, f4; u32 p8; u32 fc; struct { u32 f0, f4; } *f10; u32 f14, f18; float f1c; u8 p20[6]; u16 f26; u8 p28[4]; s32 f2c; } E;
extern E *BattleVisual_FindUnusedDisplayInstanceSlot(void *);
extern s32 Graphics_CalculateDisplayPaletteBufferSize(u32, u32);
extern s32 Heap_AllocById(s32, s32);
extern u32 Graphics_CalculateDisplayInstanceStorageSize(u32, u32);
extern void *Mem_AllocHeap5Tail(void);
extern void MI_CpuFill8(void *, u32, u32);
extern void Graphics_BuildDisplayInstanceNodes(void *, s32);
extern void BattleVisual_PrependActiveDisplay(void *, E *);
E *BattleVisual_CreateDisplayInstance(u8 *g, u32 v, u32 u, u32 i, u32 j)
{
    E *e;
    u32 a, b;
    s32 x;
    u32 n;
    e = BattleVisual_FindUnusedDisplayInstanceSlot(g);
    if (e == 0) return 0;
    e->f0 = 0;
    e->f4 = 0;
    e->fc = v;
    e->f26 = 0;
    a = *(u32 *)(g + 0x6bc + i * 4);
    b = *(u32 *)(g + 0x6bc + j * 4);
    x = Graphics_CalculateDisplayPaletteBufferSize(a, b);
    if (x == 0) x = -1; else x = Heap_AllocById(9, x);
    e->f2c = x;
    e->f18 = *(u32 *)(a + 4);
    e->f14 = 0;
    e->f1c = 0.016666668f;
    n = Graphics_CalculateDisplayInstanceStorageSize(a, b);
    e->f10 = Mem_AllocHeap5Tail();
    MI_CpuFill8(e->f10, 0, n);
    e->f10->f4 = a;
    e->f10->f0 = b;
    Graphics_BuildDisplayInstanceNodes(e->f10, e->f2c);
    BattleVisual_PrependActiveDisplay(g, e);
    return e;
}
