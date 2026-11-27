#include "types.h"

typedef struct { u8 x, y, p2, p3, b, c, d; } P;

extern s32 Unit_GetBattleSlotProperty(u32 a, u32 b);
extern s32 abs(s32 v);

s32 Battle_CompareAiTileCandidatesByMode(P *a, P *b, u32 mode, u32 *ctx)
{
    switch (mode) {
    case 0:
        if (a->b > b->b) return -1;
        if (a->b < b->b) return 1;
        break;
    case 1:
        if (a->b < b->b) return -1;
        if (a->b > b->b) return 1;
        break;
    case 2:
        if (a->c > b->c) return -1;
        if (a->c < b->c) return 1;
        break;
    case 3:
        if (a->c < b->c) return -1;
        if (a->c > b->c) return 1;
        break;
    case 4: {
        s32 da = a->c - a->b;
        s32 db = b->c - b->b;
        if (da > db) return -1;
        if (da < db) return 1;
        break;
    }
    case 5: {
        s32 da = a->c - a->b;
        s32 db = b->c - b->b;
        if (da < db) return -1;
        if (da > db) return 1;
        break;
    }
    case 6:
        if (a->d > b->d) return -1;
        if (a->d < b->d) return 1;
        break;
    case 7:
        if (a->d < b->d) return -1;
        if (a->d > b->d) return 1;
        break;
    case 8: {
        s8 px = Unit_GetBattleSlotProperty(*ctx, 0x2e);
        s8 py = Unit_GetBattleSlotProperty(*ctx, 0x2f);
        s32 da = abs(px - a->x) + abs(py - a->y);
        s32 db = abs(px - b->x) + abs(py - b->y);
        if (da < db) return -1;
        if (da > db) return 1;
        break;
    }
    case 9: {
        s8 px = Unit_GetBattleSlotProperty(*ctx, 0x2e);
        s8 py = Unit_GetBattleSlotProperty(*ctx, 0x2f);
        s32 da = abs(px - a->x) + abs(py - a->y);
        s32 db = abs(px - b->x) + abs(py - b->y);
        if (da > db) return -1;
        if (da < db) return 1;
        break;
    }
    }
    return 0;
}
