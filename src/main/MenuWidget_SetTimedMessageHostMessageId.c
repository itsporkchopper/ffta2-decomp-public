#include "types.h"
typedef struct { u16 a, b, c, d; } Q;
typedef struct {
    u8 pad0[0x7c];
    u8 state;
    u8 pad7d[0xb];
    u8 f88;
    u8 f89;
    Q q[2];
    u8 pad9a[2];
    void *f9c;
} O;
extern void UiWindow_SetLoadedRequestMessageId(void *, u32);
void MenuWidget_SetTimedMessageHostMessageId(O *o, u16 v)
{
    u16 *q;
    if (o == 0) return;
    if (o->state != 0) return;
    if (o->f9c == 0) return;
    q = (u16 *)((u8 *)((Q *)o + o->f88) + 0x8a);
    if (v == *q) return;
    *q = v;
    UiWindow_SetLoadedRequestMessageId(o->f9c, v);
}
