#include "types.h"
typedef struct { u8 p[0xc]; void (*cb)(s32); } W;
extern void Graphics_RequestScreenFadeFromFlags(u32 a, u32 b, u32 c);
extern s32 Graphics_IsLastRequestedScreenFadeComplete(void);
void WorldMap_RunScreenFade(W *w, u32 a)
{
    Graphics_RequestScreenFadeFromFlags(a, 0x10, 0);
    for (;;) {
        if (Graphics_IsLastRequestedScreenFadeComplete() != 0) return;
        w->cb(1);
    }
}
