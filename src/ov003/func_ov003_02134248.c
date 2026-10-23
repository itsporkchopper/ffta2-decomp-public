#include "types.h"

typedef struct {
    u8 pad0[0xdc];
    void *fdc;
    void *fe0;
    u8 pade4[0x160 - 0xe4];
    void *f160;
    u8 pad164[0x1c4 - 0x164];
    struct { u8 pad[0x10]; u32 f10; } *tab[16];
    u8 pad204[0x8360 - 0x204];
    void *f8360;
    void *f8364;
    void *f8368;
    void *f836c;
    void *f8370;
} G;

extern G *data_ov003_0213f0a0;
extern void func_020b26d8(void *);
extern void func_0201f188(void *);
extern void func_020a2d04(void *);
extern void func_02027e44(u32);
extern void func_ov003_02133760(s32);
extern void func_ov003_02138ea8(void);

void func_ov003_02134248(void)
{
    s32 i;
    s32 z;

    if (data_ov003_0213f0a0->f160 != 0) {
        func_020b26d8(data_ov003_0213f0a0->f160);
        data_ov003_0213f0a0->f160 = 0;
    }
    if (data_ov003_0213f0a0->fe0 != 0) {
        func_0201f188(data_ov003_0213f0a0->fe0);
        data_ov003_0213f0a0->fe0 = 0;
    }
    if (data_ov003_0213f0a0->f8370 != 0) {
        func_0201f188(data_ov003_0213f0a0->f8370);
        data_ov003_0213f0a0->f8370 = 0;
    }
    func_ov003_02133760(0);
    if (data_ov003_0213f0a0->f8368 != 0) {
        func_020a2d04(data_ov003_0213f0a0->f8368);
        data_ov003_0213f0a0->f8368 = 0;
    }
    if (data_ov003_0213f0a0->fdc != 0) {
        func_0201f188(data_ov003_0213f0a0->fdc);
        data_ov003_0213f0a0->fdc = 0;
    }
    i = 0;
    z = i;
    goto cond;
body:
    if (data_ov003_0213f0a0->tab[i] != 0) {
        func_02027e44(data_ov003_0213f0a0->tab[i]->f10);
        *(u16 *)data_ov003_0213f0a0->tab[i] = z;
        data_ov003_0213f0a0->tab[i] = (void *)z;
    }
    i++;
cond:
    if (i < 0x10) goto body;
    func_ov003_02138ea8();
    if (data_ov003_0213f0a0->f8360 != 0) {
        func_0201f188(data_ov003_0213f0a0->f8360);
        data_ov003_0213f0a0->f8360 = 0;
    }
}
