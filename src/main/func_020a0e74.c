#pragma opt_strength_reduction off
#include "types.h"
typedef struct { u32 a, b, c, d, e; } E;
typedef struct { u32 a, b; u8 *c; } N;
typedef struct { u32 pad[2]; u32 f8, fc; } R;
typedef struct { u32 v[4]; } A;
extern E data_0212f12c[];
extern E data_0212f130[];
extern E data_0212f13c[];
extern E data_0212f0dc[];
extern E data_0212f0e0[];
extern u8 data_0212f25c[];
extern u8 data_0212f054[];
extern N *data_0212f048[2];
extern const u32 data_0211a934[4];
extern const u32 data_0211a944[4];
extern const u32 data_0211a954[4];
extern void func_020a0c84(u32);
extern void func_02009594(void *, u32, u32);
extern void func_020a16c8(u32);
extern void *func_02042798(u32);
extern void func_020a2398(void);
extern void func_020a25c8(void);
extern R *func_020861a0(void *, u32, u32);
extern void func_02085864(R *, void *);
extern void func_020a20fc(u32);
extern u32 func_020a2120(u32, u32);
extern void func_020a21fc(u32, void *, u32, u32, u32);

void func_020a0e74(u32 mode) {
    u32 i;
    R *r;
    func_020a0c84(mode);
    func_02009594(data_0212f12c, 0, 0x12c);
    i = 0;
    goto c0;
b0:
    func_020a16c8(i);
    i++;
c0:
    if (i < 0xf) goto b0;
    switch (mode) {
    default:
        data_0212f12c[0].a = 0x58000;
        data_0212f12c[0].b = 0x2000;
        data_0212f12c[1].a = 0x40000;
        data_0212f12c[1].b = 0x14000;
        data_0212f12c[8].a = 0x5a000;
        data_0212f12c[8].b = 0x6000;
        data_0212f12c[11].a = 0x54000;
        data_0212f12c[11].b = 0x4000;
        data_0212f12c[2].a = 0x2a000;
        data_0212f12c[2].b = 0x4000;
        break;
    case 2:
    case 3:
        data_0212f048[0] = func_02042798(0x14);
        func_02009594(data_0212f048[0], 0, 0x14);
        func_020a2398();
        data_0212f048[0]->a = 0x2e000;
        data_0212f048[0]->b = 0x12000;
        r = func_020861a0(data_0212f054, 6, 0x14);
        r->f8 = data_0212f048[0]->a;
        r->fc = data_0212f048[0]->b;
        func_02085864(r, (u8 *)data_0212f048[0] + 8);
        data_0212f048[1] = func_02042798(0x14);
        func_02009594(data_0212f048[1], 0, 0x14);
        func_020a25c8();
        data_0212f048[1]->a = 0;
        data_0212f048[1]->b = 0x800;
        r = func_020861a0(data_0212f054, 6, 0x14);
        r->f8 = data_0212f048[1]->a;
        r->fc = data_0212f048[1]->b;
        func_02085864(r, (u8 *)data_0212f048[1] + 8);
        {
            A z, a;
            u32 *zp, *ap;
            a = *(const A *)data_0211a934;
            zp = z.v; ap = a.v;
            zp[0] = 0; zp[1] = 0; zp[2] = 0; zp[3] = 0;
            i = 0;
            goto c1;
b1:
            func_02009594(&data_0212f0dc[i], 0, 0x14);
            func_020a20fc(i);
            data_0212f0dc[i].a = zp[i];
            data_0212f0e0[i].a = ap[i];
            r = func_020861a0(data_0212f054, 3, 0x14);
            r->f8 = data_0212f0dc[i].a;
            r->fc = data_0212f0e0[i].a;
            func_02085864(r, &data_0212f0dc[i].c);
            if (i != 0) {
                u32 n = func_020a2120(i, 0x20);
                func_02009594(data_0212f25c, 0, 0x20);
                func_020a21fc(i, data_0212f25c, n, 0x20, 0);
            }
            i++;
c1:
            if (i < 4) goto b1;
        }
        data_0212f12c[0].a = 0x58000;
        data_0212f12c[0].b = 0x2000;
        data_0212f12c[1].a = 0x40000;
        data_0212f12c[1].b = 0x14000;
        data_0212f12c[8].a = 0x5a000;
        data_0212f12c[8].b = 0x6000;
        data_0212f12c[11].a = 0x54000;
        data_0212f12c[11].b = 0x4000;
        data_0212f12c[2].a = 0x2a000;
        data_0212f12c[2].b = 0x4000;
        break;
    case 4: case 5: case 6: case 7: case 8: case 10:
        data_0212f12c[13].a = 0;
        data_0212f12c[13].b = 0x2c000;
        data_0212f12c[14].a = 0x2e00;
        data_0212f12c[14].b = 0x1200;
        i = 13;
        goto c2;
b2:
        if (i < 8) {
            r = func_020861a0(data_0212f054, 4, 0x14);
        } else if (i < 13) {
            r = func_020861a0(data_0212f054, 3, 0x14);
        } else {
            r = func_020861a0(data_0212f054, 6, 0x14);
        }
        r->f8 = data_0212f12c[i].a;
        r->fc = data_0212f130[i].a;
        func_02085864(r, &data_0212f12c[i].c);
        data_0212f13c[i].a = i;
        i++;
c2:
        if (i <= 14) goto b2;
        {
            A z, a;
            u32 *zp, *ap;
            a = *(const A *)data_0211a944;
            zp = z.v; ap = a.v;
            zp[0] = 0; zp[1] = 0; zp[2] = 0; zp[3] = 0;
            i = 0;
            goto c3;
b3:
            func_02009594(&data_0212f0dc[i], 0, 0x14);
            func_020a20fc(i);
            data_0212f0dc[i].a = zp[i];
            data_0212f0e0[i].a = ap[i];
            r = func_020861a0(data_0212f054, 3, 0x14);
            r->f8 = data_0212f0dc[i].a;
            r->fc = data_0212f0e0[i].a;
            func_02085864(r, &data_0212f0dc[i].c);
            if (i != 0) {
                u32 n = func_020a2120(i, 0x20);
                func_02009594(data_0212f25c, 0, 0x20);
                func_020a21fc(i, data_0212f25c, n, 0x20, 0);
            }
            i++;
c3:
            if (i < 4) goto b3;
        }
        data_0212f12c[0].a = 0x58000;
        data_0212f12c[0].b = 0x2000;
        data_0212f12c[1].a = 0x2c000;
        data_0212f12c[1].b = 0x2e000;
        data_0212f12c[8].a = 0x5a000;
        data_0212f12c[8].b = 0x6000;
        data_0212f12c[11].a = 0;
        data_0212f12c[11].b = 0;
        data_0212f12c[2].a = 0;
        data_0212f12c[2].b = 0;
        break;
    case 9:
        {
            A z, a;
            u32 *zp, *ap;
            a = *(const A *)data_0211a954;
            zp = z.v; ap = a.v;
            zp[0] = 0; zp[1] = 0; zp[2] = 0; zp[3] = 0;
            i = 0;
            goto c4;
b4:
            func_02009594(&data_0212f0dc[i], 0, 0x14);
            func_020a20fc(i);
            data_0212f0dc[i].a = zp[i];
            data_0212f0e0[i].a = ap[i];
            r = func_020861a0(data_0212f054, 3, 0x14);
            r->f8 = data_0212f0dc[i].a;
            r->fc = data_0212f0e0[i].a;
            func_02085864(r, &data_0212f0dc[i].c);
            i++;
c4:
            if (i < 4) goto b4;
        }
        data_0212f12c[0].a = 0x40000;
        data_0212f12c[0].b = 0x20000;
        data_0212f12c[1].a = 0;
        data_0212f12c[1].b = 0;
        data_0212f12c[8].a = 0x10000;
        data_0212f12c[8].b = 0x30000;
        data_0212f12c[11].a = 0;
        data_0212f12c[11].b = 0;
        data_0212f12c[2].a = 0;
        data_0212f12c[2].b = 0;
        break;
    }
    data_0212f12c[3].a = 0xc00;
    data_0212f12c[3].b = 0xc00;
    data_0212f12c[9].a = 0x1800;
    data_0212f12c[9].b = 0x1600;
    data_0212f12c[4].a = 0;
    data_0212f12c[4].b = 0x4000;
    data_0212f12c[5].a = 0;
    data_0212f12c[5].b = 0x200;
    data_0212f12c[6].a = 0;
    data_0212f12c[6].b = 0x4000;
    data_0212f12c[7].a = 0x4000;
    data_0212f12c[7].b = 0x200;
    data_0212f12c[10].a = 0;
    data_0212f12c[10].b = 0x4000;
    data_0212f12c[12].a = 0x3e00;
    data_0212f12c[12].b = 0x200;
    i = 0;
    goto c5;
b5:
    if (i < 8) {
            r = func_020861a0(data_0212f054, 4, 0x14);
        } else if (i < 13) {
            r = func_020861a0(data_0212f054, 3, 0x14);
        } else {
            r = func_020861a0(data_0212f054, 6, 0x14);
        }
    r->f8 = data_0212f12c[i].a;
    r->fc = data_0212f130[i].a;
    func_02085864(r, &data_0212f12c[i].c);
    data_0212f13c[i].a = i;
    i++;
c5:
    if (i < 0xd) goto b5;
}
