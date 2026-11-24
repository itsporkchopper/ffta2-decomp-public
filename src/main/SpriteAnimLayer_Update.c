#include "types.h"

extern u32 SpriteAnim_GetPaletteSize(u32 a);
extern u8 *List_FindByKey(void *l, u32 k);
extern u8 *SpriteResource_RequestFrameGraphics(void *c, u32 a, u32 b, void *d);
extern s32 func_020837b8(u32 a);
extern s32 func_0208364c(u32 a, u32 b, u32 c, u32 d);
extern void SpriteAnim_FreeTextureRange(void *g, u32 v);
extern u32 SpriteAnim_AllocTextureRange(void *g, u32 v);
extern void SpriteAnim_FreePaletteRange(void *g, u32 v);
extern u32 SpriteAnim_AllocPaletteRange(void *g, u32 v);
extern void SpriteAnim_OnFrameGraphicsLoaded(void);

typedef u32 (*Fn1)(u32);
typedef void (*Fn1v)(u32);
typedef s32 (*Fn5)(u32, u32, u32, u32, u32);

typedef struct {
    u8 pad[0x10];
    s16 *f10;
} Tab;

static inline BOOL hibit(u32 k)
{
    return (k & 0x80000000) != 0;
}

typedef struct {
    u8 pad[0x10];
    u8 *f10;
} Arr;

typedef struct {
    u8 pad[0x10];
    u8 *f10;
    u8 pad2[4];
    Arr *f18;
    u16 f1c;
} Scr;

typedef struct {
    Scr *f0;
    u8 *f4;
    u8 *f8;
    u8 *fc;
    u32 f10;
    u32 f14;
    u32 f18;
    u32 f1c;
    u32 f20;
    u32 f24;
    u16 f28;
    u8 b2a;
    u8 b2b;
    u8 pad2c[4];
    s8 b30;
    s8 b31;
    s16 s32_;
    s16 s34;
    u16 f36;
    u16 f38;
    u8 pad3a[2];
    s32 (*f3c)(u32, u32, u32, u32, u32);
    u32 f40;
} P;

typedef struct {
    u8 pad[0x3dc4];
    void *f3dc4;
    u8 pad2[0x3dcc - 0x3dc8];
    void *f3dcc;
} C;

typedef struct {
    u8 pad[0x5fa0];
    C *fa0;
} G;

typedef struct {
    u8 pad[8];
    s32 f8;
    u8 pad2[4];
    u32 f10;
    u8 pad3[0x64 - 0x14];
    void *f64;
    void *f68;
} Obj;


#pragma opt_propagation off

u32 SpriteAnimLayer_Update(G *g, P *p, u32 a2, u32 a3, u32 flags, u32 x6, u32 x7)
{
    u32 r2;
    u8 *cur;
    Obj *obj;
    u32 ret = 0;
    u8 *r6;
    u32 r7;
    u32 loaded;
    u32 r4;
    u32 key;

    if ((flags & 1) == 0) return 0;
    if (p->s32_ < p->s34) {
        cur = p->f8;
        if (cur != 0 && p->f28 != 0xffff) goto l56c;
        cur = (u8 *)p->f0->f10 + 4 + p->b31 * 16;
        p->f8 = cur;
    } else {
        cur = (u8 *)p->f0->f10 + 4 + p->b30 * 16;
        p->f8 = cur;
    }
l56c:
    if ((p->f36 & 0x10) == 0) {
        p->f8 = cur;
        if ((flags & 0x200) == 0 && (p->f36 & 1) == 0) {
            p->s32_ = p->s32_ + 1;
            if (p->s32_ >= p->s34) p->s32_ = p->s34;
            if (p->s34 != 0) {
                if (p->s34 == 0) goto l664;
                if (p->s34 > p->s32_) goto l664;
            }
            if ((flags & 0x400) == 0) {
                if (*(s16 *)p->f0->f10 <= p->b31 + 1) ret |= 2;
            }
            p->b31 = p->b30;
            cur = (u8 *)p->f0->f10 + 4 + p->b30 * 16;
            p->f8 = cur;
            p->s32_ = (ret & 2) ? *(u16 *)(cur + 2) : 0;
            p->s34 = *(u16 *)(cur + 2);
            p->b30 = p->b30 + 1;
            if (*(s16 *)p->f0->f10 > p->b30) goto l664;
            if ((flags & 0x400) != 0) {
                p->b30 = 0;
                ret |= 4;
                goto l664;
            }
            p->b30 = *(s16 *)p->f0->f10 - 1;
        }
    }
l664:
    if (x7 != 0 || (p->f36 & 8)) goto l1b1c;
    r7 = SpriteAnim_GetPaletteSize(p->f0->f10[3]);
    if (cur[0] == 1) {
        if (p->f28 == cur[7] && (flags & 0x100)) goto l918;
        loaded = 0;
        if (p->fc != 0) return ret;
        key = cur[7] | (p->f0->f1c << 16);
        obj = (Obj *)List_FindByKey(g->fa0->f3dc4, key);
        if (obj == 0) {
            key = ((p->f0->f1c << 16) | cur[7]) | 0x80000000;
            obj = (Obj *)List_FindByKey(g->fa0->f3dc4, key);
            if (obj == 0) {
                p->fc = SpriteResource_RequestFrameGraphics(g->fa0, p->f0->f1c, cur[7], p->f0);
                if (((Obj *)p->fc)->f64 == 0) {
                    ((Obj *)p->fc)->f64 = (void *)SpriteAnim_OnFrameGraphicsLoaded;
                    ((Obj *)p->fc)->f68 = g;
                }
                return ret;
            }
        }
        r6 = p->f0->f18->f10 + cur[7] * 8;
        if (p->b2a == cur[1] + p->b2b) r7 = 0;
        if (func_020837b8(*(u16 *)(r6 + 2) + r7) == 0) {
            p->f36 |= 0x10;
            return ret;
        }
        p->f36 &= ~0x10;
        if (*(u16 *)(r6 + 2) != p->f18) {
            if (p->f14 != 0) {
                if (flags & 0x100000) {
                    SpriteAnim_FreeTextureRange(g, p->f10);
                } else {
                    (*(Fn1v *)((u8 *)g + 0x5fc0))(p->f10);
                }
            }
            if (flags & 0x100000) {
                p->f10 = SpriteAnim_AllocTextureRange(g, *(u16 *)(r6 + 2));
                loaded = 1;
            } else {
                p->f10 = (*(Fn1 *)((u8 *)g + 0x5fb8))(*(u16 *)(r6 + 2));
                loaded = 1;
            }
        }
        p->f18 = *(u16 *)(r6 + 2);
        p->f14 = obj->f10;
        if (loaded != 0 || (flags & 0x40000000) == 0) {
            if (func_0208364c(0, p->f10, p->f14, p->f18) == 0) {
                p->f36 |= 0x10;
                return ret;
            }
        }
        p->f36 &= ~0x10;
        if (hibit(key)) {
            obj->f8 = obj->f8 - 1;
        }
        p->f4 = p->f0->f18->f10 + *(u16 *)r6;
        ret |= 1;
        p->f28 = cur[7];
    }
l918:
    if (cur[0] == 1 || cur[0] == 5) {
        p->f38 = cur[1];
    }
    r4 = p->f38 & 0xff;
    if ((flags & 0x10000) || (p->f36 & 2)) {
        r2 = 1;
    } else {
        r2 = 0;
    }
    if (p->f36 & 0x20) r2 = 0;
    if (p->b2a != r4 + p->b2b && r2 != 0 && r7 != 0) {
        if (func_020837b8(r7) == 0) {
            p->f36 |= 0x10;
            return ret;
        }
        p->f36 &= ~0x10;
        if (r7 != p->f24) {
            if (p->f20 != 0) {
                if (flags & 0x100000) {
                    SpriteAnim_FreePaletteRange(g, p->f1c);
                } else {
                    (*(Fn1v *)((u8 *)g + 0x5fc4))(p->f1c);
                }
            }
            if (flags & 0x100000) {
                p->f1c = SpriteAnim_AllocPaletteRange(g, r7);
            } else {
                p->f1c = (*(Fn1 *)((u8 *)g + 0x5fbc))(r7);
            }
        }
        p->f24 = r7;
        r6 = List_FindByKey(g->fa0->f3dcc, p->f0->f1c);
        if (x6 != 0 && (p->f36 & 2) == 0) {
            p->f20 = x6;
        } else {
            p->f20 = (u32)(*(u8 **)(r6 + 0x10) + r4 * 16 + p->f24 * p->b2b);
        }
        if ((flags & 0x20000) == 0) {
            if (p->f3c != 0) {
                if (p->f3c(1, p->f1c, p->f20, p->f24, p->f40) == 0) {
                    p->f36 |= 0x10;
                    return ret;
                }
            } else {
                if (func_0208364c(1, p->f1c, p->f20, p->f24) == 0) {
                    p->f36 |= 0x10;
                    return ret;
                }
            }
            p->f36 &= ~0x10;
            p->b2a = r4 + p->b2b;
        } else {
            p->b2a = r4 + p->b2b;
        }
    }
l1b1c:
    if (p->s34 == 0 && (flags & 0x200) == 0 && ((flags & 0x400) || (ret & 2) == 0)) {
        ret |= SpriteAnimLayer_Update(g, p, a2, a3, flags, x6, x7);
    }
    return ret;
}
