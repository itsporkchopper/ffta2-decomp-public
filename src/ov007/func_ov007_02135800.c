#include "types.h"

typedef struct {
    u8 pad[11];
    u8 f;
} E;
extern u8 *data_ov007_02142960;
extern u16 *func_ov007_02133f48(u8 *s);
extern void func_ov007_02133708(u8 *t, u32 id, u32 a, u32 b);

#pragma opt_strength_reduction off
void func_ov007_02135800(u32 a, u8 *out, s32 n)
{
    u8 t[0x54];
    u8 *q;
    s32 i;
    if (data_ov007_02142960 == 0) {
        return;
    }
    func_ov007_02133708(t, *func_ov007_02133f48(data_ov007_02142960), a, n);
    i = 0;
    q = t + 11;
    goto cond;
body:
    out[i] = q[i * 12];
    i++;
cond:
    if (i < n) goto body;
}
#pragma opt_strength_reduction reset
