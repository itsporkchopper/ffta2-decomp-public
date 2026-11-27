#include "types.h"
typedef struct N { struct N *next; u8 p[0xc]; u32 f10, f14; u8 p1[8]; s16 f20, f22; u8 p2[4]; u8 f28; } N;
typedef struct { u8 p[0x24]; s32 x, y; u8 p2[4]; } B;
typedef struct { u8 p[0x6ac]; N *f6ac; } G;
extern char abs_0007b800[];
extern void MTX_Identity43_(B *);
extern void MTX_Scale43_(B *, u32, u32, u32);
extern BOOL BattleVisual_IsNumericDisplayNode(N *);
extern void Graphics_DrawDisplayInstance(u32, B *, u32, u32, u32, u32);
void BattleVisual_DrawActiveDisplays(G *g)
{
    B b;
    u32 k;
    N *n;
    MTX_Identity43_(&b);
    MTX_Scale43_(&b, 0x1000, 0x1000, 0x80000);
    k = (u32)abs_0007b800;
    n = g->f6ac;
    goto cond;
body:
    b.x = n->f20;
    b.y = n->f22;
    Graphics_DrawDisplayInstance(n->f10, &b, n->f28, n->f14, 1, BattleVisual_IsNumericDisplayNode(n) ? k + 0x4000 : k);
    n = n->next;
cond:
    if (n != 0) goto body;
}
