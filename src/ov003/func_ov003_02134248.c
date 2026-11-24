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

extern G *gWorldMap;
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

    if (gWorldMap->f160 != 0) {
        func_020b26d8(gWorldMap->f160);
        gWorldMap->f160 = 0;
    }
    if (gWorldMap->fe0 != 0) {
        func_0201f188(gWorldMap->fe0);
        gWorldMap->fe0 = 0;
    }
    if (gWorldMap->f8370 != 0) {
        func_0201f188(gWorldMap->f8370);
        gWorldMap->f8370 = 0;
    }
    func_ov003_02133760(0);
    if (gWorldMap->f8368 != 0) {
        func_020a2d04(gWorldMap->f8368);
        gWorldMap->f8368 = 0;
    }
    if (gWorldMap->fdc != 0) {
        func_0201f188(gWorldMap->fdc);
        gWorldMap->fdc = 0;
    }
    i = 0;
    z = i;
    goto cond;
body:
    if (gWorldMap->tab[i] != 0) {
        func_02027e44(gWorldMap->tab[i]->f10);
        *(u16 *)gWorldMap->tab[i] = z;
        gWorldMap->tab[i] = (void *)z;
    }
    i++;
cond:
    if (i < 0x10) goto body;
    func_ov003_02138ea8();
    if (gWorldMap->f8360 != 0) {
        func_0201f188(gWorldMap->f8360);
        gWorldMap->f8360 = 0;
    }
}
