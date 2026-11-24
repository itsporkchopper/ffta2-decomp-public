#include "types.h"

typedef struct R {
    u8 pad0[4];
    s16 s4;
    s16 s6;
    u16 u8;
    u16 ua;
} R;

typedef struct G {
    u8 pad[0x1c];
    u32 f1c;
} G;

extern G *data_ov006_02136200;
extern R *func_020b1084(void *, u32, u32, void *);
extern void func_020b278c(void *, s32, s32, u32, u32);
extern void func_020b25c8(void *);
extern s32 Stub_ReturnZero(void *, u32);

s32 func_ov006_02133038(u8 *a, u32 *b)
{
    if (*b == 1) {
        R *r;
        u32 f = data_ov006_02136200->f1c;
        if (a == 0) {
            r = 0;
        } else {
            r = func_020b1084(a + 0x24, f, 0, a);
        }
        func_020b278c(a, r->s4, r->s6, r->u8, r->ua);
        func_020b25c8(a);
    } else {
        return Stub_ReturnZero(a, 0);
    }
    return 0;
}
