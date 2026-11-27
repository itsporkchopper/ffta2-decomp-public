#include "types.h"
typedef struct { u8 pad[0x9c]; u8 f0 : 1; u8 f1 : 1; u8 f2 : 1; u8 f3 : 1; u8 f4 : 1; u8 f5 : 1; } S;
extern u32 Auction_GetAssignmentGroupIndex(void);
extern S *Auction_GetSavedState(void);
u32 Auction_TestMappedAssignmentGroupFlag(void)
{
    u32 r = Auction_GetAssignmentGroupIndex();
    S *p = Auction_GetSavedState();
    switch (r) {
    case 1: if (p->f1) return 1; return 0;
    case 2: if (p->f2) return 1; return 0;
    case 3: if (p->f3) return 1; return 0;
    case 4: if (p->f4) return 1; return 0;
    case 5: if (p->f5) return 1; return 0;
    }
    return 0;
}
