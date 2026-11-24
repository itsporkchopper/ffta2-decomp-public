#include "types.h"

extern void func_020a2b30(u32 a);
extern void func_020a2b54(u32 a);
extern void Sound_PlayMenuEffect(void);

void Auction_PlaySound(u32 a)
{
    if (a & 0x8000) {
        func_020a2b30(a & 0x7fff);
    } else if (a & 0x4000) {
        func_020a2b54(a & 0x3fff);
    } else {
        Sound_PlayMenuEffect();
    }
}
