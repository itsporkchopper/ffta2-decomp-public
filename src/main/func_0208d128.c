#include "types.h"
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_common_subs off

typedef struct { s16 v; u16 f0 : 1; u16 f1 : 1; } Cell;
typedef struct {
    s16 x, y, f4, f6, f8;
    u8 fa, fb;
    u32 w;
    Cell c[4][2];
} S;
typedef struct { s16 x, y, z, u, v, pad; } Q;
typedef struct { u16 f0 : 1; u16 f1 : 1; } FW;
#define FWAT(b, c) ((FW *)((u8 *)(b) + (c) * 8))

extern void func_02009650(void *, void *, u32);

#define COPYMOD(DH, DX, OP) \
    func_02009650(&q[0], &q[1], 12); \
    q[1].y += (DH); \
    q[1].v += (DH); \
    func_02009650(&q[1], &q[2], 12); \
    q[2].x += (DX); \
    q[2].u OP (DX); \
    func_02009650(&q[0], &q[3], 12); \
    q[3].x += (DX); \
    q[3].u OP (DX)

void func_0208d128(s32 unused, S *sp0, s32 unused2)
{
    Q q[4];
    volatile u32 total;
    volatile s32 state;
    u8 col;
    s32 fl;
    S *s;
    s16 cv;
    s32 h;
    s32 r1;
    s32 em;
    s16 t;
    s32 c8;
    FW *fw, *fp, *fp2;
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
            if (r1 != total) {
                state = 1;
                break;
            }
            if (s->w & 1) {
                q[0].x = s->x;
                q[0].y = s->y;
                q[0].z = cv;
                q[0].u = s->f4 + 0x1e;
                q[0].v = s->f6;
                h = s->fb << 19;
                COPYMOD(h >> 16, 0x20, -=);
            } else {
                q[0].x = s->x;
                q[0].y = s->y;
                q[0].z = cv;
                q[0].u = s->f4;
                q[0].v = s->f6;
                h = s->fb << 19;
                COPYMOD(h >> 16, 0x20, +=);
            }
            cnt = total;
            em = 1;
            state = 1;
            break;
        case 1:
            cv = s->c[0][0].v;
            fl = s->c[0][0].f0;
            col = 0;
            fw = (FW *)((u8 *)s + 0x12);
            goto s1_cc;
        s1_cb:
            fp = FWAT(fw, col);
            if (fp->f1 == 0 && s->c[col][0].v == cv && fp->f0 == fl) r1 = (u8)(r1 + 1);
            col = (u8)(col + 1);
        s1_cc:
            if (col < s->fb) goto s1_cb;
            if (r1 != s->fb) {
                state = 2;
                break;
            }
            if (s->w & 1) {
                t = s->f4 + 0x10;
                q[0].x = s->x;
                q[0].y = s->y;
                q[0].z = cv;
                q[0].u = t + 0xe;
                q[0].v = s->f6;
                h = s->fb << 19;
                COPYMOD(h >> 16, 0x10, -=);
            } else {
                q[0].x = s->x;
                q[0].y = s->y;
                q[0].z = cv;
                q[0].u = s->f4;
                q[0].v = s->f6;
                h = s->fb << 19;
                COPYMOD(h >> 16, 0x10, +=);
            }
            em = 1;
            col = 0;
            fw = (FW *)((u8 *)s + 0x12);
            goto s1_fc;
        s1_fb:
            *(u16 *)FWAT(fw, col) |= 2;
            col = (u8)(col + 1);
        s1_fc:
            if (col < s->fb) goto s1_fb;
            cnt = (u8)(cnt + s->fb);
            state = 2;
            break;
        case 2:
            cv = s->c[0][1].v;
            fl = s->c[0][1].f0;
            col = 0;
            fw = (FW *)((u8 *)s + 0x16);
            goto s2_cc;
        s2_cb:
            fp = FWAT(fw, col);
            if (fp->f1 == 0 && s->c[col][1].v == cv && fp->f0 == fl) r1 = (u8)(r1 + 1);
            col = (u8)(col + 1);
        s2_cc:
            if (col < s->fb) goto s2_cb;
            if (r1 == s->fb) {
                if (s->w & 1) {
                    q[0].x = s->x + 0x10;
                    q[0].y = s->y;
                    q[0].z = cv;
                    q[0].u = s->f4 + 0xe;
                    q[0].v = s->f6;
                    h = s->fb << 19;
                    COPYMOD(h >> 16, 0x10, -=);
                } else {
                    q[0].x = s->x + 0x10;
                    q[0].y = s->y;
                    q[0].z = cv;
                    q[0].u = s->f4 + 0x10;
                    q[0].v = s->f6;
                    h = s->fb << 19;
                    COPYMOD(h >> 16, 0x10, +=);
                }
                em = 1;
                col = 0;
                fw = (FW *)((u8 *)s + 0x16);
                goto s2_fc;
            s2_fb:
                *(u16 *)FWAT(fw, col) |= 2;
                col = (u8)(col + 1);
            s2_fc:
                if (col < s->fb) goto s2_fb;
                cnt = (u8)(cnt + s->fb);
            }
            state = 3;
            col = 0;
            break;
        case 3:
            fw = (FW *)((u8 *)s + 0x12);
            fp = FWAT(fw, col);
            if (fp->f1 != 0) goto s3_n;
            fp2 = FWAT((FW *)((u8 *)s + 0x16), col);
            if (fp2->f1 != 0) goto s3_n;
            cv = s->c[col][0].v;
            if (cv != s->c[col][1].v) goto s3_n;
            if (fp->f0 != fp2->f0) goto s3_n;
            fl = fp->f0;
            c8 = col << 3;
            if (s->w & 1) {
                q[0].x = s->x;
                q[0].y = s->y + c8;
                q[0].z = cv;
                q[0].u = s->f4 + 0x1e;
                q[0].v = s->f6 + c8;
                COPYMOD(8, 0x20, -=);
            } else {
                q[0].x = s->x;
                q[0].y = s->y + c8;
                q[0].z = cv;
                q[0].u = s->f4;
                q[0].v = s->f6 + c8;
                COPYMOD(8, 0x20, +=);
            }
            *(u16 *)fp |= 2;
            cnt = (u8)(cnt + 2);
            *(u16 *)fp2 |= 2;
            em = 1;
        s3_n:
            col = (u8)(col + 1);
            if (col == s->fb) {
                state = 4;
                col = 0;
            }
            break;
        case 4:
            fp = FWAT((FW *)((u8 *)s + 0x12), col);
            if (fp->f1 != 0) goto s4_n;
            fl = fp->f0;
            cv = s->c[col][0].v;
            c8 = col << 3;
            if (s->w & 1) {
                t = s->f4 + 0x10;
                q[0].x = s->x;
                q[0].y = s->y + c8;
                q[0].z = cv;
                q[0].u = t + 0xe;
                q[0].v = s->f6 + c8;
                COPYMOD(8, 0x10, -=);
            } else {
                q[0].x = s->x;
                q[0].y = s->y + c8;
                q[0].z = cv;
                q[0].u = s->f4;
                q[0].v = s->f6 + c8;
                COPYMOD(8, 0x10, +=);
            }
            *(u16 *)fp |= 2;
            cnt = (u8)(cnt + 1);
            em = 1;
        s4_n:
            col = (u8)(col + 1);
            if (col == s->fb) {
                state = 5;
                col = 0;
            }
            break;
        case 5:
            fp = FWAT((FW *)((u8 *)s + 0x16), col);
            if (fp->f1 != 0) goto s5_n;
            fl = fp->f0;
            cv = s->c[col][1].v;
            c8 = col << 3;
            if (s->w & 1) {
                q[0].x = s->x + 0x10;
                q[0].y = s->y + c8;
                q[0].z = cv;
                q[0].u = s->f4 + 0xe;
                q[0].v = s->f6 + c8;
                COPYMOD(8, 0x10, -=);
            } else {
                q[0].x = s->x + 0x10;
                q[0].y = s->y + c8;
                q[0].z = cv;
                q[0].u = s->f4 + 0x10;
                q[0].v = s->f6 + c8;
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
            s32 zz;
            u32 i;
            if (fl != 0) zz = q[0].z + 0x68;
            else zz = q[0].z + 0x48;
            *(vu32 *)0x4000500 = 1;
            *(vu32 *)0x4000480 = (u16)s->f8;
            i = 0;
            goto ec;
        eb:
            *(vu32 *)0x4000488 = (u16)((q[i].v << 20) >> 16) << 16 | (u16)((q[i].u << 20) >> 16);
            *(vu32 *)0x400048c = (u16)q[i].y << 16 | (u16)q[i].x;
            *(vu32 *)0x400048c = (u16)(s16)zz;
            i++;
        ec:
            if (i < 4) goto eb;
            *(vu32 *)0x4000504 = 0;
        }
    } while (cnt != total);
}
