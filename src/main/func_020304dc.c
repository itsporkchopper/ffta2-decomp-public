#include "types.h"
typedef struct {
    u8 b0; u8 b1; u8 f2_0 : 1; u8 f2_1 : 1; u8 f2_2 : 1; u8 pad2 : 5; u8 f3_0 : 1; u8 pad3 : 7;
    u8 pad[0x23c - 4];
    u8 *f23c; u8 *f240; u8 *f244; u8 *f248;
} C;
extern const char data_0211bfa0[];
extern const char data_0211bfa8[];
extern const char data_0211bfb0[];
extern s32 data_0211bf9c;
extern C *data_021289d8;
extern u32 data_027e1368;
extern s32 func_02014120(const char *a, const char *b);
extern u8 *func_02030214(s32 n, s32 i);
extern void func_02030adc(u8 *p, s32 n);
extern void func_02009650(u8 *src, u8 *dst, s32 n);
extern void func_02009594(u8 *dst, s32 v, s32 n);
extern void func_0202f5fc(u8 *a, s32 n);
extern void func_0202bdd4(u8 *a, s32 n);
extern void func_02028fe8(u8 *a, s32 n);
extern void func_02038b68(u8 *a);
extern void func_02038c34(u8 *a, s32 n);
extern void func_02038d18(u8 *a, s32 n);

#pragma opt_lifetimes off
s32 func_020304dc(u8 *buf, s32 size)
{
    u8 *p;
    u8 *end;
    u8 *r6;
    s32 len;
    s32 r8;
    u8 *q;
    s32 r10;
    s32 r11;
    s32 t;
    C *c;

    if (func_02014120((const char *)buf, data_0211bfa0) == 0) {
        data_0211bf9c = 10;
    } else if (func_02014120((const char *)buf, data_0211bfa8) == 0) {
        data_0211bf9c = 9;
    } else if (func_02014120((const char *)buf, data_0211bfb0) == 0) {
        data_0211bf9c = 8;
    } else {
        data_0211bf9c = 10;
        return 0;
    }
    p = buf + 0x10;
    end = buf + size;
    data_021289d8->f3_0 = 0;
    c = data_021289d8;
    if (c->b0 < 4 && c->b0 != 1 && c->b0 != 3) {
        c->f3_0 = 1;
    }
    goto cond;
body:
    q = p + 4;
    len = *(s32 *)p;
    if (*(u16 *)q == 0x100 && data_021289d8->f3_0) {
        c = data_021289d8;
        switch (*(u16 *)(q + 2)) {
        case 0x800:
            goto t8;
        b8:
            q += len;
            len = *(s32 *)(q - 4);
            if (q - 4 == end) goto x8;
        t8:
            if (*(u16 *)(q + 2) == 0x800) goto b8;
        x8:
            r10 = (q - p) - 4;
            if (c->f2_2) {
                c->f23c = p;
            } else {
                data_021289d8->f23c = func_02030214(r10, 0);
                func_02009650(p, data_021289d8->f23c, (r10 / 16) * 16);
            }
            r6 = data_021289d8->f23c;
            q = r6 + 4;
            r8 = *(s32 *)r6;
            data_027e1368 = *(u32 *)(q + 4);
            len = (s32)(r6 + r10);
            goto tt8;
        bb8:
            func_0202f5fc(r6 + 0xc, r8 - 0x10);
            r6 += r8;
            r8 = *(s32 *)r6;
            q = r6 + 4;
            data_027e1368 = *(u32 *)(q + 4);
            if (r6 == (u8 *)len) goto xx8;
        tt8:
            if (*(u16 *)(q + 2) == 0x800) goto bb8;
        xx8:
            len = r10;
            goto adv;
        case 0xa00:
            goto ta;
        ba:
            q += len;
            len = *(s32 *)(q - 4);
            if (q - 4 == end) goto xa;
        ta:
            if (*(u16 *)(q + 2) == 0xa00) goto ba;
        xa:
            r10 = (q - p) - 4;
            if (c->f2_2) {
                c->f240 = p;
            } else {
                data_021289d8->f240 = func_02030214(r10, 0);
                func_02009650(p, data_021289d8->f240, (r10 / 16) * 16);
            }
            r6 = data_021289d8->f240;
            q = r6 + 4;
            r8 = *(s32 *)r6;
            data_027e1368 = *(u32 *)(q + 4);
            len = (s32)(r6 + r10);
            goto tta;
        bba:
            func_0202bdd4(r6 + 0xc, r8 - 0x10);
            r6 += r8;
            r8 = *(s32 *)r6;
            q = r6 + 4;
            data_027e1368 = *(u32 *)(q + 4);
            if (r6 == (u8 *)len) goto xxa;
        tta:
            if (*(u16 *)(q + 2) == 0xa00) goto bba;
        xxa:
            len = r10;
            goto adv;
        case 0x700:
            goto t7;
        b7:
            q += len;
            len = *(s32 *)(q - 4);
            if (q - 4 == end) goto x7;
        t7:
            if (*(u16 *)(q + 2) == 0x700) goto b7;
        x7:
            r10 = (q - p) - 4;
            data_021289d8->f244 = func_02030214(r10, 0);
            func_02009650(p, data_021289d8->f244, (r10 / 16) * 16);
            r6 = data_021289d8->f244;
            q = r6 + 4;
            r8 = *(s32 *)r6;
            data_027e1368 = *(u32 *)(q + 4);
            len = (s32)(r6 + r10);
            goto tt7;
        bb7:
            func_02028fe8(r6 + 0xc, r8 - 0x10);
            r6 += r8;
            r8 = *(s32 *)r6;
            q = r6 + 4;
            data_027e1368 = *(u32 *)(q + 4);
            if (r6 == (u8 *)len) goto xx7;
        tt7:
            if (*(u16 *)(q + 2) == 0x700) goto bb7;
        xx7:
            len = r10;
            goto adv;
        case 0x600:
        case 0x610:
        case 0x620:
            r10 = 0;
            r11 = 0;
            r6 = (u8 *)len;
            goto c1;
        b1:
            t = *(u16 *)(q + 2);
            if (t == 0x600) {
                r10 += 0x7c;
            } else if (t == 0x610) {
                t = q[0xf];
                if (t == 0) t = 0x10;
                r10 += 0x64 - (0x10 - t) * 4;
            } else {
                r10 += len;
            }
            q += len;
            r11 += len;
            len = *(s32 *)(q - 4);
            if (q - 4 == end) goto d1;
        c1:
            t = *(u16 *)(q + 2);
            if (t == 0x600 || t == 0x610 || t == 0x620) goto b1;
        d1:
            data_021289d8->f248 = func_02030214(r10, 0);
            len = (s32)r6;
            q = p + 4;
            r8 = 0;
            r6 = data_021289d8->f248;
            goto c2;
        b2:
            func_02009650(q - 4, r6, (len / 16) * 16);
            t = *(u16 *)(q + 2);
            if (t == 0x600) {
                func_02009594(r6 + len, r8, 0x7c - len);
                r6 += 0x7c;
            } else if (t == 0x610) {
                t = r6[0x13];
                if (t == 0) t = 0x10;
                r6 += 0x64 - (0x10 - t) * 4;
            } else {
                r6 += len;
            }
            q += len;
            len = *(s32 *)(q - 4);
            if (q - 4 == end) goto d2;
        c2:
            t = *(u16 *)(q + 2);
            if (t == 0x600 || t == 0x610 || t == 0x620) goto b2;
        d2:
            r6 = data_021289d8->f248;
            q = r6 + 4;
            r8 = *(s32 *)r6;
            data_027e1368 = *(u32 *)(q + 4);
            len = (s32)(r6 + r10);
            goto c3;
        b3:
            if (t == 0x600) {
                func_02038b68(r6 + 0xc);
                r6 += 0x7c;
            } else if (t == 0x610) {
                func_02038c34(r6 + 0xc, r8 - 0x10);
                t = r6[0x13];
                if (t == 0) t = 0x10;
                r6 += 0x64 - (0x10 - t) * 4;
            } else {
                func_02038d18(r6 + 0xc, r8 - 0x10);
                r6 += r8;
            }
            q = r6 + 4;
            r8 = *(s32 *)r6;
            data_027e1368 = *(u32 *)(q + 4);
            if (r6 == (u8 *)len) goto d3;
        c3:
            t = *(u16 *)(q + 2);
            if (t == 0x600 || t == 0x610 || t == 0x620) goto b3;
        d3:
            len = r11;
            goto adv;
        default:
            func_02030adc(p + 4, len - 4);
            break;
        }
    } else {
        func_02030adc(p + 4, len - 4);
    }
adv:
    p += len;
cond:
    if (end != p) goto body;
    data_0211bf9c = 10;
    return 1;
}
