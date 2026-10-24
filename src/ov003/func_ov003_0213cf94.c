#include "types.h"
typedef struct { u8 pad0[8]; u32 pad1 : 22; u32 f : 1; } O;
typedef struct { s16 a; s16 b; u8 pad[0x154 - 4]; s32 w; u8 pad2[0x160 - 0x158]; } Buf;
typedef struct {
    u8 pad0[0x108]; s16 cur; s16 prev;
    u8 pad1[0x164 - 0x10c]; u8 *obj;
    u8 pad2[0x8390 - 0x168]; s8 f390; u8 pad3; u8 f392;
    u8 pad4[0x846c - 0x8393]; s32 n;
} S;
extern S *data_ov003_0213f0a0;
extern void func_ov003_02133760(u32 a);
extern void func_ov003_02133740(s32 v);
extern void func_ov003_02137538(s32 a, u32 b);
extern u32 func_020d3a5c(void);
extern void func_0204d684(u32 a, Buf *b);
extern s16 func_0204c7f0(Buf *b);
extern u32 func_020f5a20(u32 a);
extern O *func_020b1888(u8 *a, u32 b);
extern u32 func_020850f8(u32 a, u32 b, u32 c);
extern void func_020b02dc(O *o, u32 t, u32 c);
extern u32 func_0204b328(u32 t);
void func_ov003_0213cf94(u8 *p, u32 x)
{
    s32 cur = data_ov003_0213f0a0->cur;
    s32 prev = data_ov003_0213f0a0->prev;
    if (prev != cur && cur >= 0) {
        s32 id;
        s32 id2;
        u32 t;
        s32 q;
        O *o1;
        O *o2;
        O *o3;
        O *o4;
        u32 r;
        Buf buf;
        q = cur + p[1];
        func_ov003_02133760(0);
        data_ov003_0213f0a0->prev = data_ov003_0213f0a0->cur;
        id = q + 0x1388;
        if (q == 0x29) {
            if (func_020d3a5c() < 0x14a) {
                id = 0x1412;
            }
        }
        func_0204d684((u16)(s16)id, &buf);
        buf.a = 0x80;
        buf.b = data_ov003_0213f0a0->n - 1;
        buf.w = 1;
        *(s16 *)((u8 *)data_ov003_0213f0a0 + 0x8388) = func_0204c7f0(&buf);
        r = func_020f5a20(q & 0xff);
        if (r == 0xffff) {
            id2 = q + 0xe8 + 0x8000;
        } else {
            id2 = r + 0xb8 + 0x8800;
        }
        o1 = func_020b1888(data_ov003_0213f0a0->obj + 0x24, 0xb);
        o2 = func_020b1888(data_ov003_0213f0a0->obj + 0x24, 0xe);
        o3 = func_020b1888(data_ov003_0213f0a0->obj + 0x24, 0xf);
        o4 = func_020b1888(data_ov003_0213f0a0->obj + 0x24, 0x10);
        t = func_020850f8((u16)id2, 0, 0);
        func_020b02dc(o1, t, 0);
        o1->f = 1;
        if (t != 0) {
            t = func_0204b328(t);
        }
        o2->f = (t != 0);
        func_020b02dc(o2, t, 0);
        if (t != 0) {
            t = func_0204b328(t);
        }
        o3->f = (t != 0);
        func_020b02dc(o3, t, 0);
        if (t != 0) {
            t = func_0204b328(t);
        }
        o4->f = (t != 0);
        func_020b02dc(o4, t, 0);
        data_ov003_0213f0a0->f390 = 1;
        data_ov003_0213f0a0->f392 = 1;
        func_ov003_02133740(1);
        func_ov003_02137538(data_ov003_0213f0a0->cur, x);
    }
    if (data_ov003_0213f0a0->cur < 0) {
        func_ov003_02133760(0);
        if (data_ov003_0213f0a0->f390 != 0) {
            data_ov003_0213f0a0->f390 = 0;
            data_ov003_0213f0a0->f392 = 0;
            func_ov003_02133740(0);
        }
        data_ov003_0213f0a0->prev = -1;
    }
}
