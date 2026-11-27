#include "types.h"

extern void Text_ReleaseInlineItemIconResources(int);

void Auction_ReleaseItemIcon(int priorBankIndex)
{
    if (priorBankIndex >= 0) Text_ReleaseInlineItemIconResources(0);
}
