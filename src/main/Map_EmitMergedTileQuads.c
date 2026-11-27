#include "types.h"
#pragma opt_strength_reduction off
#pragma opt_common_subs off
#pragma opt_loop_invariants off

typedef struct { s16 v; u16 f0 : 1; u16 f1 : 1; } Cell;
typedef struct {
    s16 x, y, f4, f6; u16 f8;
    u8 fa, fb;
    u32 w : 1;
    Cell c[4][2];
} S;
typedef struct { s16 x, y, z, u, v, pad; } Q;
typedef struct { u16 f0 : 1; u16 f1 : 1; } FW;
#define FWAT(b, c) ((FW *)((u8 *)(b) + (c) * 8))

extern void MI_CpuCopy8(void *, void *, u32);

#define COPYMOD(DH, DX, OP) \
    MI_CpuCopy8(&q[0], &q[1], 12); \
    q[1].y += (DH); \
    q[1].v += (DH); \
    MI_CpuCopy8(&q[1], &q[2], 12); \
    q[2].x += (DX); \
    q[2].u OP (DX); \
    MI_CpuCopy8(&q[0], &q[3], 12); \
    q[3].x += (DX); \
    q[3].u OP (DX)

static inline void initq(Q *q, s16 x, s16 y, s16 z, s16 u, s16 v)
{
    q->x = x;
    q->y = y;
    q->z = z;
    q->u = u;
    q->v = v;
}

static inline s32 initqw(Q *q, S *s, s16 x, s16 y, s16 z, s16 base, s16 v)
{
    s32 u;
    s32 hh;
    u = base + 0x1e;
    hh = s->fb << 19;
    q->z = z;
    q->x = x;
    q->y = y;
    q->u = u;
    *(u16 *)&q->u = (u16)u;
    q->v = v;
    return hh;
}

#define REG(a) (*(vu32 *)(a))
static inline void G3_Color(u32 c) { REG(0x4000480) = c; }
static inline void G3_Begin(u32 p) { REG(0x4000500) = p; }
static inline void G3_End(void) { REG(0x4000504) = 0; }
static inline void G3_TexCoord(s32 s, s32 t) { REG(0x4000488) = (u32)(u16)(s16)(s >> 8) | ((u32)(u16)(s16)(t >> 8) << 16); }
static inline void G3_Vtx(s16 x, s16 y, s16 z) { REG(0x400048c) = (u32)(u16)x | ((u32)(u16)y << 16); REG(0x400048c) = (u32)(u16)z; }

void Map_EmitMergedTileQuads(s32 unused, S *sp0, s32 unused2)
{
    s32 dummy_;
    Q q[4];
    u8 total;
    s32 state;
    u8 col;
    s32 fl;
    S *s;
    s16 cv;
    s32 h;
    FW *fw, *fp, *fp2;
    s32 r1;
    s32 em;
    s16 t;
    s32 c8;
    u8 cnt;
    u8 row;

    s = sp0;
    cnt = 0;
    state = 0;
    total = (u8)(s->fb * 2);
    do {
        em = r1 = 0;
        switch (state) {
        case 0:
            cv = s->c[0][0].v;
            fl = s->c[0][0].f0;
            row = 0;
            goto s0_rc;
        s0_rb:
            col = 0;
            goto s0_cc;
        s0_cb:
            if (cv != s->c[col][row].v || fl != s->c[col][row].f0) goto s0_rn;
            r1 = (u8)(r1 + 1);
            col = (u8)(col + 1);
        s0_cc:
            if (col < s->fb) goto s0_cb;
        s0_rn:
            row = (u8)(row + 1);
        s0_rc:
            if (row < 2) goto s0_rb;
            if (r1 == total) {
            if (s->w) {
                h = initqw(&q[0], s, s->x, s->y, cv, ((volatile S *)s)->f4, s->f6);
                COPYMOD(h >> 16, 0x20, -=);
            } else {
                h = s->fb << 19;
                initq(&q[0], s->x, s->y, cv, s->f4, s->f6);
                COPYMOD(h >> 16, 0x20, +=);
            }
            cnt = total;
            em = 1;
            }
            state = 1;
            break;
        case 1:
            cv = s->c[0][0].v;
            fl = s->c[0][0].f0;
            col = 0;
            goto s1_cc;
        s1_cb:
            fp = FWAT((FW *)((u8 *)s + 0x12), col);
            if (fp->f1 == 0 && s->c[col][0].v == cv && fp->f0 == fl) r1 = (u8)(r1 + 1);
            col = (u8)(col + 1);
        s1_cc:
            if (col < s->fb) goto s1_cb;
            if (r1 == s->fb) {
            if (s->w) {
                t = s->f4 + 0x10;
                h = s->fb << 19;
                initq(&q[0], s->x, s->y, cv, t + 0xe, s->f6);
                COPYMOD(h >> 16, 0x10, -=);
            } else {
                h = s->fb << 19;
                initq(&q[0], s->x, s->y, cv, s->f4, s->f6);
                COPYMOD(h >> 16, 0x10, +=);
            }
            em = 1;
            col = 0;
            goto s1_fc;
        s1_fb:
            *(u16 *)FWAT(fw, col) |= 2;
            col = (u8)(col + 1);
        s1_fc:
            fw = (FW *)((u8 *)s + 0x12);
            if (col < s->fb) goto s1_fb;
            cnt = (u8)(cnt + s->fb);
            }
            state = 2;
            break;
        case 2:
            cv = s->c[0][1].v;
            fl = s->c[0][1].f0;
            col = 0;
            goto s2_cc;
        s2_cb:
            fp = FWAT((FW *)((u8 *)s + 0x16), col);
            if (fp->f1 == 0 && s->c[col][1].v == cv && fp->f0 == fl) r1 = (u8)(r1 + 1);
            col = (u8)(col + 1);
        s2_cc:
            if (col < s->fb) goto s2_cb;
            if (r1 == s->fb) {
                if (s->w) {
                    h = s->fb << 19;
                    initq(&q[0], s->x + 0x10, s->y, cv, (t = s->f4) + 0xe, s->f6);
                    COPYMOD(h >> 16, 0x10, -=);
                } else {
                    h = s->fb << 19;
                    initq(&q[0], s->x + 0x10, s->y, cv, s->f4 + 0x10, s->f6);
                    COPYMOD(h >> 16, 0x10, +=);
                }
                em = 1;
                col = 0;
                goto s2_fc;
            s2_fb:
                *(u16 *)FWAT(fw, col) |= 2;
                col = (u8)(col + 1);
            s2_fc:
                fw = (FW *)((u8 *)s + 0x16);
                if (col < s->fb) goto s2_fb;
                cnt = (u8)(cnt + s->fb);
            }
            col = 0;
            state = 3;
            break;
        case 3:
            c8 = col << 3;
            fp = FWAT((FW *)((u8 *)s + 0x12), col);
            if (fp->f1 != 0) goto s3_n;
            fp2 = FWAT((FW *)((u8 *)s + 0x16), col);
            if (fp2->f1 != 0) goto s3_n;
            cv = s->c[col][0].v;
            if (cv != s->c[col][1].v) goto s3_n;
            if (fp->f0 != fp2->f0) goto s3_n;
            fl = fp->f0;
            if (s->w) {
                initq(&q[0], s->x, s->y + c8, cv, (t = s->f4) + 0x1e, s->f6 + c8);
                COPYMOD(8, 0x20, -=);
            } else {
                initq(&q[0], s->x, s->y + c8, cv, s->f4, s->f6 + c8);
                COPYMOD(8, 0x20, +=);
            }
            *(u16 *)fp |= 2;
            cnt = (u8)(cnt + 2);
            *(u16 *)fp2 |= 2;
            em = 1;
        s3_n:
            col = (u8)(col + 1);
            if (col == s->fb) {
                col = 0;
                state = 4;
            }
            break;
        case 4:
            c8 = col << 3;
            fp = FWAT((FW *)((u8 *)s + 0x12), col);
            if (fp->f1 != 0) goto s4_n;
            cv = s->c[col][0].v;
            fl = fp->f0;
            if (s->w) {
                initq(&q[0], s->x, s->y + c8, cv, (t = s->f4 + 0x10) + 0xe, s->f6 + c8);
                COPYMOD(8, 0x10, -=);
            } else {
                initq(&q[0], s->x, s->y + c8, cv, s->f4, s->f6 + c8);
                COPYMOD(8, 0x10, +=);
            }
            *(u16 *)fp |= 2;
            cnt = (u8)(cnt + 1);
            em = 1;
        s4_n:
            col = (u8)(col + 1);
            if (col == s->fb) {
                col = 0;
                state = 5;
            }
            break;
        case 5:
            c8 = col << 3;
            fp = FWAT((FW *)((u8 *)s + 0x16), col);
            if (fp->f1 != 0) goto s5_n;
            cv = s->c[col][1].v;
            fl = fp->f0;
            if (s->w) {
                initq(&q[0], s->x + 0x10, s->y + c8, cv, (t = s->f4) + 0xe, s->f6 + c8);
                COPYMOD(8, 0x10, -=);
            } else {
                initq(&q[0], s->x + 0x10, s->y + c8, cv, s->f4 + 0x10, s->f6 + c8);
                COPYMOD(8, 0x10, +=);
            }
            *(u16 *)fp |= 2;
            cnt = (u8)(cnt + 1);
            em = 1;
        s5_n:
            col = (u8)(col + 1);
            break;
        }
        if (em != 0) {
            s16 zz;
            s32 i;
            if (fl != 0) zz = q[0].z + 0x68;
            else zz = q[0].z + 0x48;
            G3_Begin(1);
            G3_Color(s->f8);
            i = 0;
            goto ec;
        eb:
            { s32 x = q[i].x, y = q[i].y, u = q[i].u, v = q[i].v; G3_TexCoord(u << 12, v << 12); G3_Vtx(x, y, zz); }
            i++;
        ec:
            if (i < 4) goto eb;
            G3_End();
        }
    } while (cnt != total);
}
