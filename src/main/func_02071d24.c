#include "types.h"
typedef struct { u8 x, y; } Pt;
typedef struct { u8 pad[0xb]; u8 b0b; u8 pad2[3]; u8 b0f; u8 b10; u8 pad3[0xf]; u32 f20; } Rec;
typedef struct { u8 pad[0x90c]; struct { u8 pad[0xc]; void (*f)(s32); } *p; } Hd;
extern s32 func_020a0788(void);
extern void func_020a0798(s32);
extern s32 func_02048e08(s32);
extern void func_0203a770(s32, s32);
extern Rec *func_020cb068(s32);
extern s32 func_02045f50(Pt *, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 func_020470b4(s32);
extern Pt *func_020427d8(s32);
extern s32 func_0205d784(s32, s32, s32);
extern s32 func_020fae00(s32, s32, s32);
extern u32 *func_020fad98(void);
extern s32 func_020b4e18(s32, s32);
extern u32 func_020fad24(u32 *);
extern s32 func_020475bc(s32, s32);
extern s32 func_0209877c(s32, s32);
extern s32 func_0205d820(s32);
extern s32 func_02071c1c(s32, s32, s32, s32);
extern s32 func_02045c74(s32, s32, s32);
extern s32 func_020454e0(s32);
extern s32 func_02046f7c(s32);
extern s32 func_02066dc8(u32 *, s32);
extern s32 func_02047518(s32);
extern s32 func_02063204(u32 *, s32, Pt *, s32);
extern void func_0201f188(void *);
#pragma opt_lifetimes off
#pragma opt_propagation off
s32 func_02071d24(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h, s32 i, s32 j, s32 k, u32 *out)
{
    u32 tabA[12];
    u32 tabB[12];
    Rec *rec;
    Pt *buf;
    s32 ent, idx, r7, r11;
    s32 mode, n, cnt, s24, s2c, s30, s34, s38;
    s32 kk, ii;
    n = 0;
    mode = func_020a0788();
    if (func_02048e08(d) != 0) return 1;
    *out = 0;
    func_0203a770(*(s32 *)(a + 0xc000 + 0x4a4), 0x10);
    rec = func_020cb068(d);
    n = func_02045f50(0, b, c, d, i, e, f, (s8)g, (s8)h);
    if (n == 0) return 0;
    if (func_020470b4(d) != 0) return 1;
    buf = func_020427d8(n * 2);
    func_02045f50(buf, b, c, d, i, e, f, (s8)g, (s8)h);
    s34 = 0;
    s38 = 0;
    s30 = 0;
    s2c = 0;
    r11 = 0;
    if (mode == 1 || mode == 4) func_020a0798(4);
    else func_020a0798(s34);
    s24 = 0;
    kk = k;
    ii = i;
    idx = 0;
    goto lc;
lb:
    {
        ent = func_0205d784(a + 0x1b8 + 0x9c00, buf[idx].x, buf[idx].y);
        if (func_020fae00(a + 0x328 + 0xc400, buf[idx].x, buf[idx].y) != 0) {
            u32 *q = func_020fad98();
            BOOL bb = (func_020b4e18(b, 8) & 1) != 0;
            if (bb) r11 |= (*q >> 17) & 1;
            else r11 |= func_020fad24(q);
        }
        if (g == buf[idx].x && h == buf[idx].y) {
            s30 = 1;
            if (ent == 0) *out = 1;
        }
        r7 = 0;
        if (kk != 0) {
            if (func_0209877c(b, func_020475bc((s8)(buf[idx].x - e), (s8)(buf[idx].y - f))) != 0) r7 = 1;
        } else if (ii == 1 || (g == buf[idx].x && h == buf[idx].y)) {
            s32 t = 0;
            if (ent != 0) t = func_0205d820(ent);
            r7 = func_02071c1c(a, d, b, t);
            s24 = (u8)(s24 + 1);
            if (s24 >= 8) {
                (*((Hd *)(a + 0xc000))->p->f)(1);
                s24 = 0;
            }
        }
        if (r7 != 0) {
            s38 = 1;
            if (g == buf[idx].x && h == buf[idx].y) {
                if (ent != 0) s34 = 1;
            }
            if (e == buf[idx].x && f == buf[idx].y) {
                if (ent != 0) s2c = 1;
            }
        }
    }
    idx++;
lc:
    if (idx < n) goto lb;
    if (s2c != 0 && ((rec->f20 >> 1) & 1) == 0) {
        if (d != 0x31f) { r7 = 0; goto end; }
        if (func_02045c74(b, d, c) == 0) { r7 = 0; goto end; }
    }
    if (j == 0) {
        if (s30 == 0) {
            if (func_020454e0(d) == 0) r7 = 0;
            else r7 = s38;
            goto end;
        }
        if (rec->b10 == 2) { r7 = 1; goto end; }
        if (func_02046f7c(d) != 0 || func_02045c74(b, d, c) != 0) {
            if (rec->b10 != 8) { r7 = 1; goto end; }
        }
        r7 = (s34 != 0);
        if (rec->b10 == 8 && r7 == 0) {
            if (rec->b0f == 1) {
                if (func_02066dc8(tabB, 0xc) == 0) goto end;
                r7 = (*out != 0);
            } else {
                r7 = (*out != 0);
            }
        }
        goto end;
    }
    if (func_02047518(d) != 0 && s38 == 0) {
        cnt = func_02066dc8(tabA, 0xc);
        if (rec->b0b != 5) cnt = func_02063204(tabA, cnt, buf, n);
        if (cnt != 0) {
            r7 = 0;
            for (idx = 0; idx < cnt; idx++) {
                r7 = func_02071c1c(a, d, b, tabA[idx]);
                if (r7 != 0) goto end;
            }
            goto end;
        }
    }
    if (rec->b10 == 2) {
        r7 = (r11 != 0);
    } else if (rec->b10 == 8) {
        r7 = (s38 != 0);
    } else if (func_02046f7c(d) != 0 || func_02045c74(b, d, c) != 0) {
        r7 = (s38 != 0);
    } else {
        r7 = (s34 != 0);
    }
end:
    func_020a0798(mode);
    func_0201f188(buf);
    return r7 != 0;
}
