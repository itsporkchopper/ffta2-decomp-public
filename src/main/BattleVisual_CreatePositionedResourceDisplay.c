#include "types.h"
typedef struct { u32 f0, f4, p8, pc, f10, f14, f18, f1c; } S;
typedef struct { u32 f0, f4; u32 p8; u32 fc; S *f10; u32 f14, f18; float f1c; s16 f20, f22, f24; u8 p26[3]; u8 f29, p2a[6]; u8 f30; } E;
typedef struct { u8 p[0x18]; void *f18; } T;
typedef struct { u8 p[0x6b8]; u32 f6b8; u8 p2[0x2c]; u32 f6e8; } G;
extern BOOL BattleVisual_AcquireDisplayResource(G *, u32);
extern void BattleVisual_CalculateDisplayOverlapOffset(G *, u16 *, u32, s16 *);
extern E *BattleVisual_CreateDisplayInstance(G *, u32, u32, u32, u32);
extern u8 *List_FindByKey(u32, u32);
extern T *Graphics_FindDisplayInstanceNode(S *, u32);
extern void BattleVisual_GetDisplayTextureAddress();
extern void BattleVisual_GetSharedResourceTextureAddress();
typedef struct { u16 a, b; } Pt;
typedef struct { u16 a, b, c; } Pt3;
BOOL BattleVisual_CreatePositionedResourceDisplay(G *g, u32 v, u16 *p, u32 c)
{
    s16 off[3];
    u32 id;
    u32 t;
    E *e;
    if (v < 13) {
        id = v + 71;
        if (v == 2) t = 7; else t = 4;
    } else {
        id = v - 13;
        switch (id) {
        case 0: case 1: case 2: case 3: case 9: case 10: case 11: case 12: case 13: case 17: case 21: case 23: case 24: case 27: case 28: case 29: case 30: case 31: case 32: case 33: case 35: case 37: case 39: case 41: case 43: case 45: case 46: case 48: case 70:
            t = 2;
            break;
        case 4: case 5: case 6: case 7: case 8: case 14: case 15: case 16: case 18: case 19: case 20: case 22: case 25: case 26: case 34: case 36: case 38: case 40: case 42: case 44: case 47: case 49: case 50: case 51: case 52: case 53: case 54: case 55: case 56: case 57: case 58: case 59: case 60: case 61: case 62: case 63: case 64: case 65: case 66: case 67: case 68: case 69: case 71: case 72:
            t = 3;
            break;
        default:
            return 0;
        }
    }
    if (BattleVisual_AcquireDisplayResource(g, id) == 0) return 0;
    BattleVisual_CalculateDisplayOverlapOffset(g, p, c, off);
    e = BattleVisual_CreateDisplayInstance(g, v, 0, t, 6);
    if (e == 0) return 0;
    e->f30 = c;
    *(Pt *)&e->f20 = *(Pt *)p;
    e->f24 = p[2];
    e->f20 = e->f20 + off[0];
    e->f22 = e->f22 + off[1];
    e->f29 = id;
    e->f10->f10 = *(u32 *)(List_FindByKey(g->f6b8, id) + 0x10);
    e->f10->f14 = g->f6e8;
    e->f10->f1c = (u32)g;
    switch (t) {
    case 4:
        Graphics_FindDisplayInstanceNode(e->f10, 2)->f18 = BattleVisual_GetDisplayTextureAddress;
        break;
    case 7:
        Graphics_FindDisplayInstanceNode(e->f10, 2)->f18 = BattleVisual_GetDisplayTextureAddress;
        break;
    case 2:
        Graphics_FindDisplayInstanceNode(e->f10, 4)->f18 = BattleVisual_GetSharedResourceTextureAddress;
        Graphics_FindDisplayInstanceNode(e->f10, 8)->f18 = BattleVisual_GetDisplayTextureAddress;
        Graphics_FindDisplayInstanceNode(e->f10, 12)->f18 = BattleVisual_GetDisplayTextureAddress;
        break;
    case 3:
        Graphics_FindDisplayInstanceNode(e->f10, 4)->f18 = BattleVisual_GetSharedResourceTextureAddress;
        Graphics_FindDisplayInstanceNode(e->f10, 8)->f18 = BattleVisual_GetDisplayTextureAddress;
        Graphics_FindDisplayInstanceNode(e->f10, 12)->f18 = BattleVisual_GetDisplayTextureAddress;
        break;
    }
    e->f10->f18 = 0x1b;
    return 1;
}
