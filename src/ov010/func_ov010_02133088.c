#include "types.h"

typedef struct {
    u8 pad0[0x18];
    u32 w18;
    u8 pad1c[0xec - 0x1c];
    u32 wec;
    u32 wf0;
    u32 wf4;
    u32 wf8;
    u32 wfc;
    u32 w100;
    u32 w104;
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
#define SET(id, v) func_020afb64(func_020b1888(o->sub, id), v)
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
extern u32 func_020b27f8(void *a, u32 b);

u32 func_ov010_02133088(O *o, u32 *b)
{
    switch (*b) {
    case 1: {
        R *r;
        s32 rect[4];
        s32 i;
        u32 v = data_ov010_021357a0->w18;
        if (o == 0) {
            r = 0;
        } else {
            r = func_020b1084(o->sub, v, 1, o);
        }
        func_020b278c(o, r->h4, r->h6, r->h8, r->ha);
        func_020ca704(o->w7c);
        i = 0;
        goto cond1;
    body1: {
            W *w = func_020b1888(o->sub, data_ov010_02135728[i]);
            func_020afd00(w, 1);
            rect[0] = o->x + w->hc;
            rect[1] = o->y + w->he;
            rect[2] = w->h10 + (o->x + w->hc);
            rect[3] = w->h12 + (o->y + w->he);
            func_020ca730(o->w7c, rect, 1);
        }
        i++;
    cond1:
        if (i < 5) goto body1;
        func_020b25c8(o);
        break;
    }
    case 8: {
        G **gp;
        s32 i;
        u16 *tbl;
        W *w;
        if (data_ov010_021357a0->wec == 0) {
            SET(1, 0);
            SET(3, 1);
            SET(5, 0);
            SET(0x25, 0);
        } else {
            SET(1, 1);
            SET(3, 0);
            SET(5, 0);
            SET(0x25, 0);
        }
        if (data_ov010_021357a0->wec == 1) {
            SET(0xb, 0);
            SET(0x11, 0);
            if (data_ov010_021357a0->wfc == 1) {
                SET(0xd, 1);
                SET(0x29, 0);
            } else {
                SET(0xd, 0);
                SET(0x29, 1);
            }
        } else {
            if (data_ov010_021357a0->wfc == 1) {
                SET(0xb, 1);
                SET(0x11, 0);
            } else {
                SET(0xb, 0);
                SET(0x11, 1);
            }
            SET(0xd, 0);
            SET(0x29, 0);
        }
        if (data_ov010_021357a0->wec == 2) {
            SET(0x14, 0);
            SET(0x1a, 0);
            if (data_ov010_021357a0->wf8 == 1) {
                SET(0x16, 1);
                SET(0x2d, 0);
            } else {
                SET(0x16, 0);
                SET(0x2d, 1);
            }
        } else {
            if (data_ov010_021357a0->wf8 == 1) {
                SET(0x14, 1);
                SET(0x1a, 0);
            } else {
                SET(0x14, 0);
                SET(0x1a, 1);
            }
            SET(0x16, 0);
            SET(0x2d, 0);
        }
        if (data_ov010_021357a0->wec == 3) {
            SET(0x1d, 0);
            SET(0x23, 0);
            if (data_ov010_021357a0->w100 == 1) {
                SET(0x1f, 1);
                SET(0x31, 0);
            } else {
                SET(0x1f, 0);
                SET(0x31, 1);
            }
        } else {
            if (data_ov010_021357a0->w100 == 1) {
                SET(0x1d, 1);
                SET(0x23, 0);
            } else {
                SET(0x1d, 0);
                SET(0x23, 1);
            }
            SET(0x1f, 0);
            SET(0x31, 0);
        }
        if (data_ov010_021357a0->wec == 4) {
            SET(0x3e, 0);
            SET(0x40, 1);
            SET(0x44, 0);
            SET(0x46, 0);
        } else {
            SET(0x3e, 1);
            SET(0x40, 0);
            SET(0x44, 0);
            SET(0x46, 0);
        }
        i = 0;
        tbl = data_ov010_02135728;
        gp = &data_ov010_021357a0;
        goto cond8;
    body8: {
            w = func_020b1888(o->sub, tbl[i]);
            func_020afbc0(w, (*gp)->w108 & 0xff);
            func_020afd68(w);
        }
        i++;
    cond8:
        if (i < 5) goto body8;
        break;
    }
    default:
        return func_020b27f8(o, 0);
    }
    return 0;
}
