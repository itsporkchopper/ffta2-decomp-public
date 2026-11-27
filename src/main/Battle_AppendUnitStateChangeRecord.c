#include "types.h"
typedef struct {
    u8 pad[0x10];
    u32 f10;
    u16 f14;
    u16 b0 : 1;
    u16 b1 : 1;
    u16 b2 : 1;
    u16 b3 : 1;
} E;
typedef struct { u8 pad[0xc]; void *fc; } G;
extern E *Battle_ReserveStateChangeOrTileInteractionRecord(G *g);
extern void *List_Append(void *a, E *b);
void Battle_AppendUnitStateChangeRecord(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g, G *h)
{
    E *x = Battle_ReserveStateChangeOrTileInteractionRecord(h);
    x->f10 = a;
    if (c != 0) {
        x->f14 = 2;
    } else if (b != 0) {
        x->f14 = 1;
    } else {
        x->f14 = 0;
    }
    x->b0 = (u16)d;
    x->b1 = (u16)e;
    x->b3 = (u16)g;
    h->fc = List_Append(h->fc, x);
}
