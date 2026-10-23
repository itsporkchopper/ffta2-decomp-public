#include "types.h"
typedef struct { u8 pad[8]; u8 f8; } H;
typedef struct {
    u16 f0;
    u8 p2[0xa];
    struct { s32 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1, rest : 24; } fl;
    u8 p10[2];
    u16 f12;
    u8 p14[0x68 - 0x14];
    u8 f68[0x40];
    u8 fa8[0x1c];
    struct { s32 b0 : 1, b1 : 1, b2 : 1, b3 : 1, rest : 28; } f4c;
    u8 pc8[0xf0 - 0xc8];
    void *ff0;
    u8 pf4[0x100 - 0xf4];
    H *f100;
    u8 p104[8];
    u8 *f10c;
    u8 p110[0x184 - 0x110];
    void *f184;
    u8 p188[8];
    void *f190;
    void *f194;
    u8 p198[0x1bc - 0x198];
    void *f1bc;
} G;
extern G *data_0212eea8;
extern s32 func_0208e6cc(void);
extern s32 func_0209010c(void);
extern void func_0208c2cc(void *, s16 *, s16 *);
extern void func_0208b7ec(void *, s32, s32);
extern void func_0208c564(void *, void *);
extern s32 func_0208c608(void *);
extern void func_0201f188(void *);
extern void func_020d5f44(void);
extern void func_020d5d08(void);
extern void func_0208c048(void);
extern void func_0208f074(void);

static inline void fr(void *p) { if (p) func_0201f188(p); }

void func_0208f29c(void)
{
    if (data_0212eea8 == 0) return;
    if (data_0212eea8->f0 < 0x10) {
        while (func_0208e6cc() == 0) {}
    }
    switch (data_0212eea8->f0) {
    case 0x10: {
        s16 v[2];
        if (func_0209010c() != 0) {
            func_0208c2cc(data_0212eea8->f68, &v[1], &v[0]);
            func_0208b7ec(data_0212eea8, v[1], v[0]);
        }
        if (data_0212eea8->fl.b4 != 0 && data_0212eea8->f100 != 0) {
            u8 i = 0;
            goto cond;
        body:
            func_0208c564(data_0212eea8->f10c + i * 16, data_0212eea8->ff0);
            i++;
        cond:
            if (i < data_0212eea8->f100->f8) goto body;
        }
        if (data_0212eea8->f4c.b1 != 0) {
            data_0212eea8->f4c.b1 = 0;
        } else if (data_0212eea8->f4c.b3 != 0) {
            if (func_0208c608(data_0212eea8->fa8) != 0) data_0212eea8->f4c.b3 = 0;
        }
        data_0212eea8->f12++;
        if (data_0212eea8->f12 >= 0x38) data_0212eea8->f12 = 0;
        break;
    }
    case 0x11:
        if (data_0212eea8->f1bc != 0) { fr(data_0212eea8->f1bc); data_0212eea8->f1bc = 0; }
        if (*(void **)((u8 *)data_0212eea8 + 0x1c) != 0) { fr(*(void **)((u8 *)data_0212eea8 + 0x1c)); *(void **)((u8 *)data_0212eea8 + 0x1c) = 0; }
        if (data_0212eea8->f10c != 0) { fr(data_0212eea8->f10c); data_0212eea8->f10c = 0; }
        if (data_0212eea8->fl.b5 != 0) { func_020d5f44(); data_0212eea8->fl.b5 = 0; }
        if (data_0212eea8->f190 != 0) { fr(data_0212eea8->f190); data_0212eea8->f190 = 0; }
        if (data_0212eea8->f194 != 0) { fr(data_0212eea8->f194); data_0212eea8->f194 = 0; }
        if (data_0212eea8->f184 != 0) { fr(data_0212eea8->f184); data_0212eea8->f184 = 0; }
        func_0208c048();
        data_0212eea8->f0 = 2;
        if (data_0212eea8->fl.b1 != 0) func_0208f074();
        break;
    }
    if (data_0212eea8->fl.b5 != 0) func_020d5d08();
}
