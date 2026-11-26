#include "types.h"

typedef struct E {
    u8 b0;
    u8 b1;
    u16 h2;
    u16 h4;
    u16 h6;
    u16 h8;
} E;

extern E *WorldMapMini_FindFreeSpriteEntry(void);

void WorldMapMini_CreateSpriteEntry(u16 a, u16 b, u16 c, u8 d, u32 e)
{
    E *p = WorldMapMini_FindFreeSpriteEntry();
    p->b0 = 1;
    p->h2 = b;
    p->h4 = c;
    p->h6 = a;
    p->b1 = d;
    p->h8 = e;
}
