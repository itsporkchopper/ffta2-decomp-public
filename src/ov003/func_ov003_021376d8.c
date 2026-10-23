#include "types.h"
#pragma opt_propagation off
#pragma opt_strength_reduction off

typedef struct Slot {
    s16 h0, h2;
    s32 f4, f8;
    u8 padc[4];
    s32 f10;
    u8 pad14[0x44 - 0x14];
    s32 f44, f48;
} Slot;
typedef struct G {
    u8 pad0[0xd8]; u8 *fd8;
    u8 pad1[0x254 - 0xdc]; Slot *f254[32];
    s32 f2d4;
} G;
typedef struct { s16 x, y; } P;

extern G *data_ov003_0213f0a0;
extern s8 data_ov003_0213ee2c[];
extern s32 func_020d0bf8(u32);
extern Slot *func_ov003_02137158(void);
extern s32 func_020d0f00(s32, void *, void *);
extern void func_020d0f0c(s32, s32);

void func_ov003_021376d8(void)
{
    s32 id;
    s32 i;
    s32 v;
    P *tab;
    Slot *s;
    s32 off;
    P *q;
    id = 0x63a;
    i = 0;
    tab = (P *)(data_ov003_0213f0a0->fd8 + 8);
    data_ov003_0213f0a0->f2d4 = 0;
    goto cond;
body:
    if (func_020d0bf8((u16)id) != 0) {
        v = data_ov003_0213ee2c[i];
        if (v > -1) {
            off = v << 2;
            q = (P *)((u8 *)tab + off);
            s = func_ov003_02137158();
            data_ov003_0213f0a0->f254[data_ov003_0213f0a0->f2d4] = s;
            data_ov003_0213f0a0->f2d4++;
            s->f44 = 0x1000;
            s->h2 = 0;
            s->f4 = *(s16 *)((u8 *)tab + off) << 12;
            s->f8 = q->y << 12;
            s->f48 = 0x15bf0;
            s->f10 = func_020d0f00(12, (u8 *)s + 0x14, (u8 *)s + 0x4c);
            func_020d0f0c(s->f10, 1);
        }
    }
    id++;
    i++;
cond:
    if (id <= 0x63a + 0x19) goto body;
}
