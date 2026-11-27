#include "types.h"

extern int func_020d0f6c(int, int, int);
extern void EfxCommon_TryStartSequence(int, int);

int Auction_CreateAndStartEffect(int a, int b)
{
    int r = func_020d0f6c(a, b, 0);
    EfxCommon_TryStartSequence(r, 1);
    return r;
}
