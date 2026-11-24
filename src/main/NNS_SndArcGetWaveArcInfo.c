#include "types.h"
typedef struct T { u32 n; u32 tab[1]; } T;
typedef struct H { u8 pad[0x8c]; u8 *f8c; } H;
extern H *gNnsCurrentSoundArchive;
u8 *NNS_SndArcGetWaveArcInfo(s32 idx)
{
    H *h = gNnsCurrentSoundArchive;
    u8 *b = h->f8c;
    u32 o = *(u32 *)(b + 0x14);
    T *t = (T *)(o == 0 ? 0 : b + o);
    u32 v;
    u8 *p;
    if (t == 0) return 0;
    if (idx < 0) return 0;
    if (idx >= t->n) return 0;
    v = t->tab[idx];
    p = h->f8c;
    return v == 0 ? 0 : p + v;
}
