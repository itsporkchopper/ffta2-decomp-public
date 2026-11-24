#include "types.h"

typedef struct { s8 v; u8 b; s8 c; s8 d; s16 e; s16 f; } E;
extern E *Auction_FindFreeBlinkSprite(void);

void Auction_StartBlinkSprite(s16 a, s16 b, u8 c)
{
    E *e = Auction_FindFreeBlinkSprite();
    e->v = 1;
    e->e = a;
    e->f = b;
    e->c = 0;
    e->d = 0;
    e->b = c;
}
