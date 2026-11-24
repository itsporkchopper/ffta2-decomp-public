#include "types.h"
typedef struct {
    u8 b0; u8 b1; u8 f2_0 : 1; u8 f2_1 : 1; u8 f2_2 : 1; u8 pad2 : 5; u8 f3_0 : 1; u8 pad3 : 7;
    u8 pad[0x23c - 4];
    u8 *f23c; u8 *f240; u8 *f244; u8 *f248;
} C;
extern const char gEfxVersion10Magic[];
extern const char gEfxVersion9Magic[];
extern const char gEfxVersion8Magic[];
extern s32 gEfxParseVersion;
extern C *gEfxCurrentResourceGroup;
extern u32 data_027e1368;
extern s32 strcmp(const char *a, const char *b);
extern u8 *Mem_AllocByCategory(s32 n, s32 i);
extern void func_02030adc(u8 *p, s32 n);
extern void MI_CpuCopy8(u8 *src, u8 *dst, s32 n);
extern void MI_CpuFill8(u8 *dst, s32 v, s32 n);
extern void func_0202f5fc(u8 *a, s32 n);
extern void func_0202bdd4(u8 *a, s32 n);
extern void func_02028fe8(u8 *a, s32 n);
extern void func_02038b68(u8 *a);
extern void func_02038c34(u8 *a, s32 n);
extern void func_02038d18(u8 *a, s32 n);

#pragma opt_lifetimes off
s32 Efx_ParseResource(u8 *buf, s32 size)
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

    if (strcmp((const char *)buf, gEfxVersion10Magic) == 0) {
        gEfxParseVersion = 10;
    } else if (strcmp((const char *)buf, gEfxVersion9Magic) == 0) {
        gEfxParseVersion = 9;
    } else if (strcmp((const char *)buf, gEfxVersion8Magic) == 0) {
        gEfxParseVersion = 8;
    } else {
        gEfxParseVersion = 10;
        return 0;
    }
    p = buf + 0x10;
    end = buf + size;
    gEfxCurrentResourceGroup->f3_0 = 0;
    c = gEfxCurrentResourceGroup;
    if (c->b0 < 4 && c->b0 != 1 && c->b0 != 3) {
        c->f3_0 = 1;
    }
    goto cond;
body:
    q = p + 4;
    len = *(s32 *)p;
    if (*(u16 *)q == 0x100 && gEfxCurrentResourceGroup->f3_0) {
        c = gEfxCurrentResourceGroup;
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
                gEfxCurrentResourceGroup->f23c = Mem_AllocByCategory(r10, 0);
                MI_CpuCopy8(p, gEfxCurrentResourceGroup->f23c, (r10 / 16) * 16);
            }
            r6 = gEfxCurrentResourceGroup->f23c;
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
                gEfxCurrentResourceGroup->f240 = Mem_AllocByCategory(r10, 0);
                MI_CpuCopy8(p, gEfxCurrentResourceGroup->f240, (r10 / 16) * 16);
            }
            r6 = gEfxCurrentResourceGroup->f240;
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
            gEfxCurrentResourceGroup->f244 = Mem_AllocByCategory(r10, 0);
            MI_CpuCopy8(p, gEfxCurrentResourceGroup->f244, (r10 / 16) * 16);
            r6 = gEfxCurrentResourceGroup->f244;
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
            gEfxCurrentResourceGroup->f248 = Mem_AllocByCategory(r10, 0);
            len = (s32)r6;
            q = p + 4;
            r8 = 0;
            r6 = gEfxCurrentResourceGroup->f248;
            goto c2;
        b2:
            MI_CpuCopy8(q - 4, r6, (len / 16) * 16);
            t = *(u16 *)(q + 2);
            if (t == 0x600) {
                MI_CpuFill8(r6 + len, r8, 0x7c - len);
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
            r6 = gEfxCurrentResourceGroup->f248;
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
    gEfxParseVersion = 10;
    return 1;
}
