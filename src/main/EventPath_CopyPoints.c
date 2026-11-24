#pragma opt_lifetimes off
#include "types.h"
#pragma opt_strength_reduction off
extern u8 *EventPath_GetBuffer();
extern void MI_CpuFill8();
typedef struct { u8 a, b, c, d; } E;
u32 EventPath_CopyPoints(E *o, u32 a, s32 f)
{
    E *s;
    s32 i;
    s32 n;
    s32 x;
    s32 y;
    s = (E *)EventPath_GetBuffer(a);
    MI_CpuFill8(o, 0, 0x40);
    if (f != 0) {
        n = 0;
        x = n;
        y = n;
        i = n;
        goto c1;
    b1:
        if (s[i].b == 0xff) {
            n = i;
            goto d1;
        }
        i++;
    c1:
        if (i < 0x10) goto b1;
    d1:
        i = 0;
        goto c2;
    b2:
        {
            E *e = &s[n - i - 1];
            o->c = e->c;
            o->d = e->d;
            x = (s8)o->c;
            y = (s8)o->d;
            o++;
            i++;
        }
    c2:
        if (i < n) goto b2;
        o->c = x;
        o->d = y;
        o->b = 0xff;
    } else {
        i = 0;
        goto c3;
    b3:
        o->c = s->c;
        o->d = s->d;
        if (s->b == 0xff) {
            o->b = 0xff;
            goto end;
        }
        s++;
        o++;
        i++;
    c3:
        if (i < 0x10) goto b3;
    }
end:
    return 1;
}
