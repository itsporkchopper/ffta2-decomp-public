#pragma opt_lifetimes off
#include "types.h"
typedef struct { u16 a, b; } Pt;
typedef struct { u8 p0[8]; u32 id; } L;
typedef struct { u32 f0; L *list; } G;
typedef struct {
    u16 a, b, c, d;
    u8 *str;
    u8 w0, w1;
    u8 p0e[2];
    u32 f10, f14, f18;
    u16 f1c;
    u8 p1e[2];
    u32 f20;
    u32 flag : 1;
} A;
extern G data_021299e8;
extern u8 data_02129a28[];
extern u8 *func_021143f0(s32 a, s32 b);
extern void func_02009594(void *p, s32 v, s32 n);
extern void func_02009650(void *s, void *d, s32 n);
extern void func_0204e430(u8 *o);
extern s32 func_02085414(u8 *s, s32 v);
extern s32 func_0204a954(u32 c);
extern s32 func_0204a968(u32 c, s32 w);
extern u32 func_0204a984(u32 c);
extern u32 func_0204a9a0(u8 *p);
extern s32 func_0204ab30(u8 *s);
extern u8 *func_020fa2ac(u32 a, s32 b);
extern u32 func_02002cc0(u32 a, u32 b);
extern void func_02056830(u8 *o, s32 a, s32 b, u8 *c);
extern void func_0205691c(u8 *o, s32 a, s32 b, u8 *c, u32 d);
extern void func_02085864(u8 *o, L *l);
u32 func_02056fb4(A *a)
{
    u32 *vals;
    u8 *data;
    u32 r4;
    u8 *o;
    u8 *r6;
    u32 hi;
    u32 n;
    u8 *r9;
    struct { volatile s32 line; u32 vals[62]; } frame;
    o = func_021143f0(4, 0x3a0);
    func_02009594(o, 0, 0x3a0);
    func_0204e430(o);
    *(u32 *)(o + 8) = data_021299e8.list->id;
    *(u32 *)(o + 0xc) = 3;
    *(Pt *)(o + 0x10) = *(Pt *)&a->a;
    *(Pt *)(o + 0x14) = *(Pt *)&a->c;
    *(u32 *)(o + 0x198) = a->f14;
    func_02009594(o + 0x274, 0, 0xfc);
    *(u32 *)(o + 0x384) = a->f10;
    *(u32 *)(o + 0x388) = a->f18;
    *(u16 *)(o + 0x372) = a->f1c;
    if (a->flag == 1) {
        *(u16 *)(o + 0x10) = (256 - func_02085414(a->str, 0)) / 2;
    }
    hi = 0;
    frame.line = 0;
    r6 = a->str;
    goto cond;
body:
    n = 0;
    func_02009594(frame.vals, 0, 0xf8);
    func_02009594(data_02129a28, 0, 0x3e);
    data = data_02129a28;
    vals = frame.vals;
    goto icond;
ibody:
    if (func_0204a954(*r6) == 0) goto plain;
    r4 = func_0204a9a0(r6);
    switch (func_0204a984(*r6)) {
    default:
        r6 += 2;
        break;
    case 5:
        hi = r4;
        r6 += 2;
        break;
    case 10:
        r9 = func_020fa2ac(r4, 0);
        if (r9 == 0) {
            r6 += 2;
            break;
        }
        r4 = 0;
        goto fcond;
    fbody:
        data[n] = r9[r4];
        vals[n] = hi | func_02002cc0(*(u32 *)(o + 0x384), 4);
        r6 += 2;
        n = (u8)(n + 1);
        r4++;
    fcond:
        if (r4 < func_0204ab30(r9)) goto fbody;
        break;
    case 12:
    case 13:
    case 15:
        data[n] = *r6; r6++;
        vals[n] = hi | func_02002cc0(*(u32 *)(o + 0x384), 4);
        n = (u8)(n + 1);
        goto plain;
    }
    goto icond;
plain:
    data[n] = *r6; r6++;
    vals[n] = hi | func_02002cc0(*(u32 *)(o + 0x384), 4);
    n = (u8)(n + 1);
icond:
    if (func_0204a968(*r6, 0) != 0) goto idone;
    if (func_0204a968(*r6, 1) != 0) goto idone;
    if (*r6 != 0) goto ibody;
idone:
    o[0x274] = n;
    func_02009650(frame.vals, o + 0x278, 0xf8);
    if (func_0204a968(*r6, 1) != 0 && *r6 == 0) goto end;
    if (func_0204a954(*r6) != 0) r6++;
    frame.line = (u8)(frame.line + 1);
    r6++;
cond:
    if ((u32)(r6 - a->str) < func_0204ab30(a->str) + 1) goto body;
end:
    func_02056830(o, a->w0, a->w1, data_02129a28);
    func_0205691c(o, a->w0, a->w1, data_02129a28, a->f20);
    func_02085864(o, data_021299e8.list);
    data_021299e8.list->id++;
    return *(u32 *)(o + 8);
}
