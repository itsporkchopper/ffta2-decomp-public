#include "types.h"
#pragma opt_strength_reduction off
#pragma opt_propagation off
#define R(a) (*(vu32 *)(a))
#define REG(a) (*(vu32 *)(a))
static inline void G3_TexImageParam(u32 fmt, u32 gen, u32 s, u32 t, u32 rep, u32 flip, u32 pl0, u32 addr)
{ REG(0x40004a8) = (addr >> 3) | (fmt << 26) | (gen << 30) | (s << 20) | (t << 23) | (rep << 16) | (flip << 18) | (pl0 << 29); }
static inline void G3_TexPlttBase(u32 addr, u32 fmt) { REG(0x40004ac) = addr >> (4 - (fmt == 2)); }
static inline void G3_PolygonAttr(u32 light, u32 mode, u32 cull, u32 id, u32 alpha, u32 misc)
{ REG(0x40004a4) = light | (mode << 4) | (cull << 6) | misc | (id << 24) | (alpha << 16); }
static inline void G3_Color(u32 c) { REG(0x4000480) = c; }
static inline void G3_MtxMode(u32 m) { REG(0x4000440) = m; }
static inline void G3_PushMtx(void) { REG(0x4000444) = 0; }
static inline void G3_PopMtx(s32 n) { REG(0x4000448) = n; }
static inline void G3_Translate(s32 x, s32 y, s32 z) { REG(0x4000470) = x; REG(0x4000470) = y; REG(0x4000470) = z; }
static inline void G3_Begin(u32 p) { REG(0x4000500) = p; }
static inline void G3_End(void) { REG(0x4000504) = 0; }
static inline void G3_TexCoord(s32 s, s32 t) { REG(0x4000488) = (u32)(u16)(s16)(s >> 8) | ((u32)(u16)(s16)(t >> 8) << 16); }
static inline void G3_Vtx(s16 x, s16 y, s16 z) { REG(0x400048c) = (u32)(u16)x | ((u32)(u16)y << 16); REG(0x400048c) = (u32)(u16)z; }


extern void func_02009594(void *p, int v, int n);
extern void func_02085df8(void *p);
extern u8 func_ov000_01ffcf68(void);

typedef struct { u32 b0 : 1; u32 b1 : 1; u32 b2 : 1; u32 b3 : 1; u32 b4 : 1; u32 b5 : 1; u32 b6 : 1; u32 b7 : 1; u32 b8 : 1; } Fl;

typedef struct {
    u8 p0[0xc]; s32 fc; s16 f10; s16 f12; u16 f14; u8 f16; u8 pad17;
    u8 ent[0x168];
    s32 f180; s32 f184; s32 f188; u32 f18c; u32 f190; u8 p194[2]; u8 f196; u8 f197;
    u8 p198[0xc]; s32 f1a4; s32 f1a8; s16 f1ac; u8 p1ae[2]; s32 f1b0; u8 p1b4[0x58]; s32 f20c;
    u8 p210[0x60]; Fl fl270;
    u8 p274[0x10c]; s32 f380; u8 p384[0x2fc]; s32 f680;
} O;

static inline u32 PK(u32 hi, u32 lo)
{
    s16 h = hi >> 8;
    s16 l = lo >> 8;
    return (u16)l | ((u16)h << 16);
}
void func_0204e4ac(O *o, s32 a)
{
    s32 f = 0;
    s32 j;
    s16 A[9];
    s16 B[9];
    u8 buf[0x54];
    s32 sc;
    s32 px, py;
    s32 d;

    if (o->fl270.b2 == 0) return;
    R(0x4000440) = 1;
    R(0x4000444) = f;
    if (o->fl270.b8 == 1) {
        func_02009594(buf, 0, 0x54);
        *(s32 *)(buf + 0x20) = 0;
        *(s32 *)(buf + 4) = 0xfa;
        *(s32 *)(buf + 0xc) = 0x100000;
        *(s16 *)(buf + 0x14) = 0;
        *(s16 *)(buf + 0x16) = 0;
        *(s16 *)(buf + 0x18) = 0;
        *(s16 *)(buf + 0x1a) = 0;
        *(s32 *)(buf + 0x10) = 0xc0000;
        buf[0x1c] = o->f197;
        buf[0x1d] = func_ov000_01ffcf68();
        func_02085df8(buf);
    }
    sc = o->f1a8;
    d = 0x1000u - sc;
    py = ((u32)o->f12 << 12) + ((o->f16 >> 1) * d);
    px = ((u32)o->f10 << 12) + ((o->f14 >> 1) * d);
    px >>= 12;
    py >>= 12;
    R(0x4000470) = px;
    R(0x4000470) = py;
    R(0x4000470) = 0;
    switch (o->fc) {
    case 1:
        if (o->f380 != 1 || o->f1a4 == 3 || o->f1a4 >= 7) f = 1;
        break;
    case 2:
        if (o->f680 != 3 || o->f1a4 == 3 || o->f1a4 >= 7) f = 1;
        break;
    default:
        f = 1;
        break;
    }
    if (f != 0 && o->f1b0 > 1) func_02085df8((u8 *)o + 0x1b4);
    if (f != 0 && o->f20c > 1) func_02085df8((u8 *)o + 0x210);
    R(0x4000470) = 0;
    R(0x4000470) = 0;
    R(0x4000470) = 0u - a;
    R(0x40004a8) = (o->f18c >> 3) | ((u32)o->f180 << 26) | ((u32)o->f184 << 20) | ((u32)o->f188 << 23) | 0x30000 | 0x20000000;
    R(0x40004ac) = o->f190 >> (4 - (o->f180 == 2));
    R(0x40004a4) = 0x1b0000c0 | (o->f196 << 16);
    R(0x4000480) = (u16)o->f1ac;
    R(0x4000500) = 1;
    j = 0;
    goto cond;
body:
    {
        u8 *e = o->ent + j * 0x28;
        s32 lr, r6;
        u8 k;
        if (e[0] == 0) goto out;
        k = 0;
        R(0x4000444) = k;
        sc = o->f1a8;
        if (sc == 0x1000) {
            lr = e[2]; r6 = e[1]; R(0x4000470) = r6; R(0x4000470) = lr; R(0x4000470) = 0;
            G3_TexCoord(*(s32 *)(e + 0x8), *(s32 *)(e + 0x18));
            R(0x400048c) = 0;
            R(0x400048c) = 0;
            G3_TexCoord(*(s32 *)(e + 0xc), *(s32 *)(e + 0x1c));
            R(0x400048c) = e[6] << 16;
            R(0x400048c) = 0;
            G3_TexCoord(*(s32 *)(e + 0x10), *(s32 *)(e + 0x20));
            G3_Vtx(e[5], e[6], 0);
            G3_TexCoord(*(s32 *)(e + 0x14), *(s32 *)(e + 0x24));
            R(0x400048c) = e[5];
            R(0x400048c) = 0;
        } else {
            A[j] = (s32)(e[5] * (u32)sc) >> 12;
            B[j] = (s32)(e[6] * (u32)sc) >> 12;
            lr = *((u8 *)o + 0x19);
            r6 = *((u8 *)o + 0x1a);
            if (j < 3) {
                k = 0;
                goto s0c;
            s0b:
                lr += A[k];
                k++;
            s0c:
                if (k < j) goto s0b;
            } else if (j < 6) {
                k = 3;
                goto s3c;
            s3b:
                lr += A[k];
                k++;
            s3c:
                if (k < j) goto s3b;
                r6 += B[0];
            } else {
                k = 6;
                goto s6c;
            s6b:
                lr += A[k];
                k++;
            s6c:
                if (k < j) goto s6b;
                r6 += B[0] + B[3];
            }
            R(0x4000470) = lr;
            R(0x4000470) = r6;
            R(0x4000470) = 0;
            G3_TexCoord(*(s32 *)(e + 0x8), *(s32 *)(e + 0x18));
            R(0x400048c) = 0;
            R(0x400048c) = 0;
            G3_TexCoord(*(s32 *)(e + 0xc), *(s32 *)(e + 0x1c));
            R(0x400048c) = (u32)(u16)B[j] << 16;
            R(0x400048c) = 0;
            G3_TexCoord(*(s32 *)(e + 0x10), *(s32 *)(e + 0x20));
            R(0x400048c) = ((u32)(u16)B[j] << 16) | (u16)A[j];
            R(0x400048c) = 0;
            G3_TexCoord(*(s32 *)(e + 0x14), *(s32 *)(e + 0x24));
            R(0x400048c) = (u16)A[j];
            R(0x400048c) = 0;
        }
        R(0x4000448) = 1;
        j++;
    }
cond:
    if (j < 9) goto body;
out:
    R(0x4000504) = 0;
    R(0x4000448) = 1;
}
