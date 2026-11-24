#include "types.h"

typedef struct { u32 n : 24; u32 fl : 8; } W;
typedef struct { u32 w0; u16 h[4]; } R;

extern R *func_0201c208(u32 a);
extern W *func_0201c26c(u32 a);
extern u32 func_0201c454(u32 a);
extern u32 func_0201ca40(u32 a, u32 b, u32 c);
extern u32 func_0201c8a8(u32 a, u32 flags, u32 b, u32 c, u32 *out);
extern u32 func_0201ce30(u32 a, u32 b, u32 c, u32 d, u32 e);
extern void SND_AssignWaveArc(u32 a, u32 b, u32 c);

u32 func_0201c768(u32 a, u32 flags, u32 b, u32 c, u32 *out)
{
    R *r5 = func_0201c208(a);
    u32 r6;
    s32 r7;
    u32 r8;
    W *r4;
    u32 l4;
    u32 rc;
    if (r5 == 0) {
        return 4;
    }
    if (flags & 2) {
        r6 = func_0201ca40(r5->w0, b, c);
        if (r6 == 0) {
            return 8;
        }
    } else {
        r6 = func_0201c454(r5->w0);
    }
    r8 = flags & 4;
    for (r7 = 0; r7 < 4; r7++) {
        if (r5->h[r7] == 0xffff) {
            continue;
        }
        r4 = func_0201c26c(r5->h[r7]);
        if (r4 == 0) {
            return 5;
        }
        rc = func_0201c8a8(r5->h[r7], flags, b, c, &l4);
        if (rc != 0) {
            return rc;
        }
        if ((r4->fl & 1) && r8 != 0) {
            if (func_0201ce30(l4, r6, r7, r4->n, b) == 0) {
                return 9;
            }
        }
        if (r6 != 0 && l4 != 0) {
            SND_AssignWaveArc(r6, r7, l4);
        }
    }
    if (out != 0) {
        *out = r6;
    }
    return 0;
}
