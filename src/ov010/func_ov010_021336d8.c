#include "types.h"

typedef struct {
    u8 pad0[0x18];
    u32 w18;
    u8 pad1c[0xf0 - 0x1c];
    u32 wf0;
    u8 padf4[0x108 - 0xf4];
    u32 w108;
} G;

typedef struct {
    u32 pad[2];
    u32 w8;
    s16 hc;
    s16 he;
    u16 h10;
    u16 h12;
} W;

typedef struct {
    u8 pad[4];
    s16 h4;
    s16 h6;
    u16 h8;
    u16 ha;
} R;

typedef struct {
    u8 pad0[0x1c];
    s16 x;
    s16 y;
    u8 pad20[4];
    u8 sub[0x7c - 0x24];
    u8 w7c[1];
} O;

extern G *data_ov010_021357a0;
extern u16 data_ov010_02135728[];
extern R *func_020b1084(void *a, u32 b, u32 c, void *d);
extern void func_020b278c(void *a, s32 b, s32 c, u32 d, u32 e);
extern void func_020b25c8(void *a);
extern W *func_020b1888(void *a, u32 b);
extern void func_020afbc0(void *a, u32 b);
extern void func_020afd68(void *a);
extern void func_020afd00(void *a, u32 b);
extern void func_020afb64(void *a, u32 b);
extern void func_020ca704(void *a);
extern void func_020ca730(void *a, void *b, u32 c);
extern u32 Stub_ReturnZero(void *a, u32 b);

u32 func_ov010_021336d8(O *o, u32 *b)
{
    switch (*b) {
    case 1: {
        R *r;
        u16 ids[2];
        s32 rect[4];
        s32 i;
        u32 v = data_ov010_021357a0->w18;
        if (o == 0) {
            r = 0;
        } else {
            r = func_020b1084(o->sub, v, 3, o);
        }
        ids[0] = data_ov010_02135728[5];
        ids[1] = data_ov010_02135728[6];
        func_020b278c(o, r->h4, r->h6, r->h8, r->ha);
        func_020ca704(o->w7c);
        i = 0;
        goto cond;
    body: {
            W *w = func_020b1888(o->sub, ids[i]);
            func_020afd00(w, 1);
            rect[0] = o->x + w->hc;
            rect[1] = o->y + w->he;
            rect[2] = w->h10 + (o->x + w->hc);
            rect[3] = w->h12 + (o->y + w->he);
            func_020ca730(o->w7c, rect, 1);
        }
        i++;
    cond:
        if (i < 2) goto body;
        func_020b25c8(o);
        break;
    }
    case 8: {
        W *w;
        w = func_020b1888(o->sub, 1);
        if (data_ov010_021357a0->wf0 == 0) {
            func_020afb64(w, 0);
        } else {
            func_020afb64(w, 1);
        }
        w = func_020b1888(o->sub, 3);
        if (data_ov010_021357a0->wf0 == 0) {
            func_020afb64(w, 1);
        } else {
            func_020afb64(w, 0);
        }
        w = func_020b1888(o->sub, 8);
        if (data_ov010_021357a0->wf0 == 1) {
            func_020afb64(w, 0);
        } else {
            func_020afb64(w, 1);
        }
        w = func_020b1888(o->sub, 10);
        if (data_ov010_021357a0->wf0 == 1) {
            func_020afb64(w, 1);
        } else {
            func_020afb64(w, 0);
        }
        w = func_020b1888(o->sub, 0);
        func_020afbc0(w, data_ov010_021357a0->w108 & 0xff);
        func_020afd68(w);
        w = func_020b1888(o->sub, 7);
        func_020afbc0(w, data_ov010_021357a0->w108 & 0xff);
        func_020afd68(w);
        break;
    }
    default:
        return Stub_ReturnZero(o, 0);
    }
    return 0;
}
