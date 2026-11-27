#include "types.h"
typedef struct { u16 a, b, c, d; } Q;
typedef struct { u8 b0; u8 pad1; Q q[2]; } E;
typedef struct {
    u8 pad0[0x7c];
    u8 state;
    u8 pad7d[7];
    u8 f84;
    u8 f85;
    u16 f86;
    u8 f88;
    u8 f89;
    Q q[2];
} O;
extern E gMenuWidgetTimedMessageHostPresets[];
#pragma opt_strength_reduction off
void MenuWidget_SetTimedMessageHostPreset(O *o, s32 idx)
{
    s32 i;
    E *e;
    Q *s;
    Q *d;
    if (o->state != 0) return;
    e = &gMenuWidgetTimedMessageHostPresets[idx];
    o->f84 = idx;
    o->f89 = e->b0;
    i = 0;
    goto cond;
body:
    s = &e->q[i];
    d = &o->q[i];
    d->a = s->a;
    i++;
    d->b = s->b;
    d->c = s->c;
    d->d = s->d;
cond:
    if (i < o->f89) goto body;
    o->f85 = 0;
    o->f86 = 0;
    o->f88 = 0;
}
