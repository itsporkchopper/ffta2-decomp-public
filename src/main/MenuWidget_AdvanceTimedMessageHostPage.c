#include "types.h"
typedef struct { u16 a, b, c, d; } Q;
typedef struct {
    u8 pad0[0x7c];
    u8 state;
    u8 pad7d[8];
    u8 f85;
    u16 f86;
    u8 f88;
    u8 f89;
    Q q[2];
    u8 pad9a[2];
    void *f9c;
} O;
extern void UiWindow_SetLoadedRequestMessageId(void *, u32);
s32 MenuWidget_AdvanceTimedMessageHostPage(O *o)
{
    if (o->state != 0) return 0;
    if (o->f88 == o->f89) return 1;
    o->f88++;
    if (o->f88 == o->f89) return 1;
    if (o->f9c != 0) UiWindow_SetLoadedRequestMessageId(o->f9c, o->q[o->f88].a);
    o->f85 = 0;
    o->f86 = 0;
    return 0;
}
