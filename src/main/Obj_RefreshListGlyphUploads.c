#include "types.h"

extern s32 Text_BuildGlyphUpload(s32 a, s32 b, s32 c, s32 d);

typedef struct {
    u8 pad0[0x14];
    s32 f14;
    s32 f18;
    u8 pad1[0x11c - 0x1c];
    s32 f11c;
    u8 pad2[0x148 - 0x120];
    u32 f148;
} O;

typedef struct {
    u8 pad0[0x198];
    s32 f198;
    u8 pad1[0x274 - 0x19c];
    O *a[0x80];
    O *b[0x80];
    u8 pad2[0x68c - 0x674];
    u8 f68c;
    u8 f68d;
    u8 f68e;
    u8 f68f;
    u8 pad3[0x81c - 0x690];
    s32 *f81c;
} S;

#pragma opt_lifetimes off
#pragma opt_propagation off
void Obj_RefreshListGlyphUploads(S *s)
{
    s32 m, i;
    s32 lo = s->f68e - s->f68f;
    s32 hi = lo + s->f68d;
    i = 0;
    m = lo - 1;
    goto cond;
body:
    {
        O *p = s->a[i];
        O *q = s->b[i];
        if (i >= m && i <= hi) {
            s32 j = i - m;
            s32 u = s->f81c[j];
            s32 k = s->f68d + 2;
            s32 w = s->f81c[k + j];
            if (u != -1 && p != 0) {
                p->f14 = u;
                p->f18 = Text_BuildGlyphUpload(u, p->f11c, s->f198, 0);
                p->f148 |= 0x80;
            }
            if (w != -1 && q != 0) {
                q->f14 = w;
                q->f18 = Text_BuildGlyphUpload(w, q->f11c, s->f198, 0);
                q->f148 |= 0x80;
            }
        }
    }
    i++;
cond:
    if (i < s->f68c) goto body;
}
