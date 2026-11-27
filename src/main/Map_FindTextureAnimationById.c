#include "types.h"
typedef struct { u8 *p; u8 pad[12]; } E;
typedef struct { u8 pad0[8]; u8 n; } H;
typedef struct {
    u8 pad[0xc];
    s32 pad2 : 4;
    s32 fl : 1;
    s32 rest : 27;
    u8 pad3[0xf0];
    H *h100;
    u8 pad4[8];
    E *e10c;
} G;
extern G *gMapControl;
extern s32 Map_IsLoaded(u32);
E *Map_FindTextureAnimationById(u32 id)
{
    G *g;
    u8 i;
    H *h;
    E *e;
    if (Map_IsLoaded(id) == 0) return 0;
    g = gMapControl;
    if (g->fl == 0) return 0;
    h = g->h100;
    if (h == 0) return 0;
    i = 0;
    goto cond;
body:
    e = g->e10c + i;
    if (*e->p == id) return e;
    i++;
cond:
    if (i < ((volatile H *)g->h100)->n) goto body;
    return 0;
}
