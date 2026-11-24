#include "types.h"

typedef struct {
    u8 pad0[0x6c];
    void *p;
    u8 pad70[0x61c - 0x70];
    u32 w61c;
} G;

extern G *data_ov011_02143ca0;
extern s32 func_ov011_02142d54(void *);
extern void Task_Kill(void *);

void func_ov011_02141014(void *a) {
    G *g = data_ov011_02143ca0;
    if (func_ov011_02142d54(g->p) == 0) return;
    Task_Kill(a);
    g->w61c = 0;
}
