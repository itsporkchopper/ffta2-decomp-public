#include "types.h"
typedef struct N { struct N *next; } N;
typedef struct { u8 p[0xa4]; u8 fa4; } R;
typedef struct { u8 p[0x10]; R *f10; } O;
extern u32 gClearedFogDensityTable[];
extern s32 gActiveFogEffectCount;
extern void G3X_SetFogTable(void *p);
extern void Map_SetLayerFogEnabled(s32 a, s32 b);
extern u8 *Battle_GetContext(void);
extern void UnitActor_SetFogEnabled(N *n, s32 v);
void Fog_CleanupEffectState(O *o)
{
    u8 i = 0;
    R *r = o->f10;
    N *n;
    s32 v;
    goto c;
b:
    gClearedFogDensityTable[i] = 0;
    i++;
c:
    if (i < 8) goto b;
    G3X_SetFogTable(gClearedFogDensityTable);
    if (r->fa4 & 1) {
        Map_SetLayerFogEnabled(0, 0);
    }
    if (r->fa4 & 2) {
        Map_SetLayerFogEnabled(2, 0);
    }
    if (r->fa4 & 4) {
        Map_SetLayerFogEnabled(1, 0);
    }
    if (r->fa4 & 8) {
        n = *(N **)(Battle_GetContext() + 0xc358);
        v = 0;
        goto c2;
    b2:
        UnitActor_SetFogEnabled(n, v);
        n = n->next;
    c2:
        if (n != 0) goto b2;
    }
    gActiveFogEffectCount--;
}
