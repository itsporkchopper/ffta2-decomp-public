#include "types.h"

typedef struct {
    u8 on;
    u8 flag : 1;
    u8 padf : 7;
    u16 f2;
    s16 f4;
    s16 f6;
} Slot;

typedef struct O {
    u32 f0;
    struct O *parent;
    struct O *child[4];
    u8 count;
    u8 idx;
    u8 pad1a[0x48 - 0x1a];
    Slot slots[2];
    s32 f58;
    s32 f5c;
    s16 f60;
    u8 f62;
    u8 f63;
    u32 f64;
    s16 f68;
    u8 pad6a[0x78 - 0x6a];
    u32 b0 : 1;
    u32 b1 : 1;
    u32 b2 : 1;
    u32 b3 : 1;
    u32 b4 : 1;
    u32 b5 : 1;
    u32 b6 : 1;
    u32 b7 : 1;
    u32 b8 : 1;
    u32 pad9 : 1;
    u32 busy : 1;
    u32 id : 8;
    u32 rest : 13;
} O;

typedef struct { u32 a, b, c; } V3;

extern const V3 data_0211a9b0;
extern u32 gFrameCounter;
extern const s16 data_02114774[];
extern s32 UiObj_CallHandler(O *o, V3 *v);
extern u32 _u32_div_f(u32 a, u32 b);

void func_020b2148(O *o, s32 mode)
{
    V3 v = data_0211a9b0;
    u32 t;
    u32 rem;
    u32 q;

    if (o == 0) {
        return;
    }
    if (mode != 0) {
        v.a = 3;
        UiObj_CallHandler(o, &v);
        if (o->slots[0].on != 0) {
            t = o->slots[0].f2;
            switch (o->f62) {
            case 0:
            case 1:
                o->f58 = t;
                o->f5c = gFrameCounter;
                o->f60 = 0;
                o->b8 = 1;
                break;
            case 4:
                rem = o->f58 - (gFrameCounter - o->f5c);
                if (t != o->f58) {
                    rem = _u32_div_f(t * rem, o->f58);
                }
                o->f58 = t;
                o->f5c = gFrameCounter - rem;
                q = _u32_div_f(rem << 14, t);
                o->f60 = data_02114774[((u16)q >> 4) * 2];
                break;
            default:
                return;
            }
        }
        o->f62 = 2;
        o->f63 = 0;
    } else {
        v.a = 4;
        UiObj_CallHandler(o, &v);
        if (o->b2 == 0) goto off;
        if (o->slots[1].on != 0) {
            t = o->slots[1].f2;
            switch (o->f62) {
            case 0:
            case 3:
                o->f58 = t;
                o->f5c = gFrameCounter;
                o->f60 = 0x1000;
                o->b8 = 1;
                break;
            case 2:
                rem = o->f58 - (gFrameCounter - o->f5c);
                if (t != o->f58) {
                    rem = _u32_div_f(t * rem, o->f58);
                }
                o->f58 = t;
                o->f5c = gFrameCounter - rem;
                q = _u32_div_f((t - rem) << 14, t);
                o->f60 = data_02114774[((u16)q >> 4) * 2];
                break;
            default:
                return;
            }
        }
        o->f62 = 4;
        o->f63 = 1;
        return;
    off:
        o->f62 = 1;
        o->f63 = 0xff;
    }
}
