#include "types.h"

typedef struct G {
    u8 pad0[0xc0];
    void *fc0;
    void *fc4;
    void *fc8;
    void *fcc;
    void *fd0;
    void *fd4;
    void *fd8;
    u8 paddc[0x8];
    void *fe4;
    void *fe8;
    u8 padec[0x58];
    void *f144;
    void *f148;
    void *f14c;
    void *f150;
    void *f154;
    void *f158;
    void *f15c;
    u8 pad160[0x4];
    void *f164;
    void *f168;
    void *f16c;
    void *f170;
    void *f174;
    u8 pad178[0x14];
    void *f18c;
    void *f190;
    void *f194;
    void *f198;
    void *f19c;
    void *f1a0;
    void *f1a4;
    void *f1a8;
    void *f1ac;
    u8 pad1b0[0x81bc];
    void *f836c;
    void *f8370;
    u8 pad8374[0x8393-0x8374];
    u8 b8393;
} G;
typedef struct Self {
    void *pad[3];
    void (*wait)(s32);
} Self;

extern G *data_ov003_0213f0a0;
extern void *data_0212f280;
extern void func_020b26d8(void *);
extern void func_020a2d04(void *);
extern void func_0201f188(void *);
extern void func_020e0f6c(void);
extern s32 func_020b204c(s32);
extern void func_ov003_021377d0(void);
extern void func_0201dcb8(void *);
extern void func_020912e4(void);
extern void func_ov003_021337b4(void);
extern void func_02026e88(void);
extern void func_02083d20(void);
extern void func_020a3924(void *);
extern void func_020a2c4c(void);
extern void func_020a3cb8(void);
extern void func_020b1950(void);
extern void func_020cae98(s32);
extern void func_ov003_02136d40(Self *, s32);
extern void func_020a152c(void);

void func_ov003_02136e2c(Self *self)
{
    s32 r5, r6;
    func_020b26d8(data_ov003_0213f0a0->f144);
    func_020b26d8(data_ov003_0213f0a0->f148);
    func_020b26d8(data_ov003_0213f0a0->f14c);
    func_020b26d8(data_ov003_0213f0a0->f150);
    func_020b26d8(data_ov003_0213f0a0->f154);
    func_020b26d8(data_ov003_0213f0a0->f158);
    func_020b26d8(data_ov003_0213f0a0->f15c);
    func_020b26d8(data_ov003_0213f0a0->f164);
    func_020b26d8(data_ov003_0213f0a0->f168);
    func_020b26d8(data_ov003_0213f0a0->f16c);
    func_020b26d8(data_ov003_0213f0a0->f174);
    if (data_ov003_0213f0a0->f170 != 0) {
        func_020b26d8(data_ov003_0213f0a0->f170);
    }
    if (data_ov003_0213f0a0->f836c != 0) {
        func_020a2d04(data_ov003_0213f0a0->f836c);
        data_ov003_0213f0a0->f836c = 0;
    }
    if (data_ov003_0213f0a0->fe8 != 0) {
        func_020a2d04(data_ov003_0213f0a0->fe8);
        data_ov003_0213f0a0->fe8 = 0;
    }
    func_0201f188(data_ov003_0213f0a0->f8370);
    func_020e0f6c();
    r5 = 1;
    r6 = 0;
    for (;;) {
        if (func_020b204c(r6) != 0) break;
        self->wait(r5);
    }
    func_ov003_021377d0();
    self->wait(2);
    func_0201dcb8(data_ov003_0213f0a0->f190);
    func_0201dcb8(data_ov003_0213f0a0->f194);
    func_0201dcb8(data_ov003_0213f0a0->f198);
    func_0201dcb8(data_ov003_0213f0a0->f19c);
    func_0201dcb8(data_ov003_0213f0a0->f1a0);
    func_0201dcb8(data_ov003_0213f0a0->f1a4);
    func_0201dcb8(data_ov003_0213f0a0->f1a8);
    func_0201dcb8(data_ov003_0213f0a0->f1ac);
    func_020912e4();
    func_ov003_021337b4();
    data_ov003_0213f0a0->b8393 = 0;
    func_02026e88();
    func_02083d20();
    func_020a3924(data_ov003_0213f0a0->f18c);
    func_020a3924(data_0212f280);
    data_0212f280 = 0;
    func_020a2c4c();
    func_020a3cb8();
    func_020b1950();
    func_020cae98(8);
    func_020cae98(9);
    func_020cae98(0xb);
    func_020cae98(0xa);
    func_0201f188(data_ov003_0213f0a0->fc0);
    func_0201f188(data_ov003_0213f0a0->fc8);
    func_0201f188(data_ov003_0213f0a0->fcc);
    func_0201f188(data_ov003_0213f0a0->fd0);
    func_0201f188(data_ov003_0213f0a0->fd4);
    func_0201f188(data_ov003_0213f0a0->fc4);
    func_0201f188(data_ov003_0213f0a0->fd8);
    if (data_ov003_0213f0a0->fe4 != 0) {
        func_0201f188(data_ov003_0213f0a0->fe4);
    }
    func_ov003_02136d40(self, 0x10);
    func_0201f188(data_ov003_0213f0a0);
    data_ov003_0213f0a0 = 0;
    func_020a152c();
}
