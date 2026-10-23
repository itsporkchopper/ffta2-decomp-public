#include "types.h"
typedef struct { u8 pad[4]; s16 id; } C;
typedef struct {
    u8 pad0[0x1dc]; u16 f1dc, f1de; u32 f1e0; u8 pad1[8];
    u8 b0 : 2; u8 b2 : 1; u8 b3 : 1; u8 pad2 : 4;
    u8 pad3[0xb];
    s32 f1f8;
} G;
extern G *data_021289dc;
extern void func_02039f58(void *, void *);

void func_0203a008(void *a, C *b, s32 c) {
    if (a == 0 || b == 0) return;
    if (c < 2) {
        func_02039f58(a, b);
        return;
    }
    data_021289dc->b2 = 1;
    data_021289dc->b3 = 0;
    data_021289dc->f1f8 = b->id;
    data_021289dc->f1dc = c;
    data_021289dc->f1de = c;
    data_021289dc->f1e0 = 0x1000;
}
