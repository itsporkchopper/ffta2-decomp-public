#include "types.h"

extern void AuctionSub_PlayMenuSound(u32);
extern u8 *AuctionSub_QueueSprite(s32, s32, s32, s32, s32);
extern void AuctionSub_DeactivateSpriteEntry(u8 *);

typedef struct { u32 a; u32 b; } S6;
typedef struct { u8 pad[8]; S6 *p; void (*cb)(s32); } S7;

void AuctionSub_RunRowSpriteSequenceTask(S7 *obj)
{
    u8 *e;
    S6 *s;
    AuctionSub_PlayMenuSound(0x8019);
    s = obj->p;
    e = AuctionSub_QueueSprite(8, 0x80, (s->b << 5) + 0x60, 0, 2);
    do {
        obj->cb(2);
        (*(s16 *)(e + 6))++;
    } while (*(s16 *)(e + 6) != 0x1f);
    obj->cb(2);
    AuctionSub_DeactivateSpriteEntry(e);
    s->a = 1;
}
