#include "types.h"

typedef struct { u16 a; u16 a2; u16 b; u16 c; u16 d; } S;
extern void Auction_BuildBidderOrderWithRandomTies(void);
extern int Auction_FindBidderOrderTieStart(int);

void Auction_IncrementSpecialBidderOrderCounter(S *s)
{
    Auction_BuildBidderOrderWithRandomTies();
    switch (Auction_FindBidderOrderTieStart(0x20)) {
    case 0:
        s->b++;
        if (s->b > 999) s->b = 999;
        break;
    case 1:
        s->c++;
        if (s->c > 999) s->c = 999;
        break;
    case 2:
        s->d++;
        if (s->d > 999) s->d = 999;
        break;
    }
}
