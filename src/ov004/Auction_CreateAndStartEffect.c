#include "types.h"

extern int EfxCommon_CreateInstanceHandleFromByteId(int, int, int);
extern void EfxCommon_TryStartSequence(int, int);

int Auction_CreateAndStartEffect(int a, int b)
{
    int effectHandle = EfxCommon_CreateInstanceHandleFromByteId(a, b, 0);
    EfxCommon_TryStartSequence(effectHandle, 1);
    return effectHandle;
}
