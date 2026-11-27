#include "types.h"

typedef struct {
    u8 pad0[0x40];
    s32 f40, f44;
    u8 pad48[8];
    s32 f50;
} T;
typedef struct {
    u8 pad0[0xb8];
    s32 fb8, fbc;
    u8 fc0, fc1;
    u8 padc2[2];
    s32 fc4;
} U;
typedef struct {
    s32 w0, w4;
    u8 b8, b9, ba;
} Out1;
typedef struct {
    u8 pad0[0x88];
    u8 f88;
    u8 pad89[9];
    u16 lo:6;
    u16 f92:1;
    u16 pad92:9;
    u8 pad94[4];
    U *f98;
    U *f9c;
    u8 pad_a0[4];
    void *fa4;
    void *fa8;
} O;
typedef struct { s32 x, y, z; } Out2;
typedef struct { u8 pad[0xa]; s16 fa; } V;

extern V *Efx_GetSpriteSequenceEntryAtTime(void *, s32, s32);
extern T *Efx_GetSpriteFrameByIndex(void *, s32, s32);
extern void Efx_GetSpriteFrameTextureInfo(void *, T *, void *);

void *EfxElementResource_GetComponentTextureData(O *o, Out1 *out, Out2 *out2, s32 d) {
    switch (o->f88) {
    case 0:
        return 0;
    case 1: {
        U *u = o->f98;
        if (u == 0) return 0;
        u = *(U **)((u8 *)u + 0x184);
        if (u == 0) return 0;
        u = *(U **)u;
        if (u == 0) return 0;
        out->w0 = u->fb8;
        out->w4 = u->fbc;
        out->b8 = u->fc4;
        out->b9 = u->fc0;
        out->ba = u->fc1;
        return u;
    }
    case 2: {
        U *u = o->f9c;
        if (u == 0) return 0;
        out->w0 = u->fb8;
        out->w4 = u->fbc;
        out->b8 = u->fc4;
        out->b9 = u->fc0;
        out->ba = u->fc1;
        return u;
    }
    case 3: {
        T *t;
        if (o->fa4 == 0) return 0;
        if (o->fa8 != 0) {
            V *v = Efx_GetSpriteSequenceEntryAtTime(o->fa8, d, o->f92);
            if (v == 0) return 0;
            d = v->fa;
        }
        t = Efx_GetSpriteFrameByIndex(o->fa4, d, o->f92);
        if (t == 0) return 0;
        Efx_GetSpriteFrameTextureInfo(o->fa4, t, out);
        out2->x = t->f40;
        out2->y = t->f44;
        out2->z = t->f50 - t->f40;
        return t;
    }
    case 4:
        return 0;
    }
    return 0;
}
