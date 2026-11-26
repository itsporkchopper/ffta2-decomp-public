#include "types.h"

typedef struct B { u8 pad[0x9f]; u8 x : 3; u8 f3 : 1; u8 f4 : 1; u8 f5 : 1; u8 f6 : 1; u8 f7 : 1; u8 g0 : 1; } B;
extern B *func_020e89a0(void);

u32 AuctionSub_HasAnyProgressChoiceFlag(void)
{
    B *p = func_020e89a0();
    return p->f4 | p->f3 | p->f5 | p->f6 | p->f7 | p->g0;
}
