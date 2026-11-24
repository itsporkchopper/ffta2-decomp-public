#include "types.h"

typedef struct { u32 a, b; } P8;
typedef struct { u8 t; u8 pad; u16 y; u16 x; u8 pad2[6]; } Ent;

extern void SND_GetFirstInstDataPos(P8 *p);
extern u32 SND_GetNextInstData(u32 a, Ent *e, P8 *p);
extern u32 NnsSndArc_LoadSingleWave(u32 a, u32 b, u32 c, u32 d);

u32 NnsSndArc_LoadInstrumentWaves(u32 a, u32 b, u32 c, u32 d, u32 e)
{
    Ent ent;
    P8 s1;
    P8 s0;
    SND_GetFirstInstDataPos(&s0);
    s1 = s0;
    if (b == 0) {
        return 0;
    }
    if (SND_GetNextInstData(b, &ent, &s1) != 0) {
        do {
            if (ent.t == 1 && c == ent.x) {
                if (NnsSndArc_LoadSingleWave(a, ent.y, d, e) == 0) {
                    return 0;
                }
            }
        } while (SND_GetNextInstData(b, &ent, &s1) != 0);
    }
    return 1;
}
