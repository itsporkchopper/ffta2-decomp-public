#include "types.h"

typedef struct {
    s32 type;
    u8 mode;
    u8 pad[3];
    void *f8;
    s32 fc;
    s32 pad10[2];
} P;

extern s32 Text_GetLineLength(u8 *s);
extern s32 Text_Concat(u8 *d, u8 *s, u8 *t);
extern s32 Text_Copy(u8 *d, u8 *s);
extern u8 Text_EncodeDecimalDigit(s32 v);
extern u8 Text_EncodeAsciiLetter(s32 v);
extern u8 Text_EncodeAsciiSymbol(s32 v);
extern u8 Text_MakeControlCode(s32 v);
extern u8 Text_MakeControlArgument(s32 a, s32 b);
extern s32 Text_ExtractDecimalFieldDigit(s32 h, s32 i);
extern s32 Text_GetDecimalFieldWidth(s32 h);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern u8 *Text_ResolveSubstitution(void *p, s32 n);

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_common_subs off
s32 Text_FormatEncodedValue(u8 *dst, P *p)
{
    u8 buf[0x100];
    P sub;
    s32 n;
    s32 i;
    u8 *out;
    s32 h;
    s32 flag;
    s32 j;
    s32 base;
    s32 t;
    s32 c;

    out = 0;
    n = 0;
    if (p->mode == 0) {
        base = 0;
        out = dst;
    } else if (p->mode == 1) {
        base = Text_GetLineLength(dst);
        out = buf;
    }
    t = p->type;
    switch (t) {
    default:
        return base;
    case 0:
    case 1:
        n = p->fc;
        flag = 1;
        j = 0;
        h = *(s32 *)p->f8;
        if (t == 1) flag = j;
        i = n - 1;
        goto c01;
b01:
        {
            s32 r = Text_ExtractDecimalFieldDigit(h, i + 1);
            if (r != 0) flag = 0;
            if (flag == 0) {
                out[j] = Text_EncodeDecimalDigit(r);
                j++;
            } else if (h == 0 && i == 0) {
                out[j] = Text_EncodeDecimalDigit(r);
                j++;
            } else {
                MI_CpuFill8(&sub, 0, 0x18);
                sub.type = 6;
                j += Text_FormatEncodedValue(out + j, &sub) - 1;
            }
            i--;
        }
c01:
        if (i >= 0) goto b01;
        out[j] = 0;
        if (p->mode == 1) Text_Concat(dst, dst, out);
        return j + 1 + base;
    case 2:
        h = *(s32 *)p->f8;
        n = Text_GetDecimalFieldWidth(h);
        i = n - 1;
        flag = i;
        goto c2;
b2:
        out[flag - i] = Text_EncodeDecimalDigit(Text_ExtractDecimalFieldDigit(h, i + 1));
        i--;
c2:
        if (i >= 0) goto b2;
        out[n] = 0;
        if (p->mode == 1) Text_Concat(dst, dst, out);
        return n + 1 + base;
    case 5:
    case 6:
    case 7:
        switch (t) {
        case 5:
            out[0] = Text_MakeControlCode(0xd);
            out[1] = Text_MakeControlArgument(0xd, (s32)p->f8);
            n += 2;
            break;
        case 6:
            out[0] = Text_MakeControlCode(0xd);
            out[1] = Text_MakeControlArgument(0xd, 6);
            n += 2;
            break;
        case 7:
            out[0] = 1;
            n += 1;
            break;
        }
        out[n] = 0;
        if (p->mode == 1) Text_Concat(dst, dst, out);
        return n + 1 + base;
    case 3:
        i = (s32)p->f8;
        goto c3;
b3:
        out[n] = Text_EncodeAsciiLetter(c);
        n++;
c3:
        if ((c = ((s8 *)i)[n]) != 0) goto b3;
        out[n] = 0;
        if (p->mode == 1) Text_Concat(dst, dst, out);
        return n + 1 + base;
    case 4:
        i = (s32)p->f8;
        goto c4;
b4:
        {
            if (c >= 0x30 && c <= 0x39) {
                out[n] = Text_EncodeDecimalDigit(c - 0x30);
            } else if ((c >= 0x61 && c <= 0x7a) || (c >= 0x41 && c <= 0x5a)) {
                out[n] = Text_EncodeAsciiLetter(c);
            } else {
                out[n] = Text_EncodeAsciiSymbol(c);
            }
            n++;
        }
c4:
        if ((c = ((s8 *)i)[n]) != 0) goto b4;
        out[n] = 0;
        if (p->mode == 1) Text_Concat(dst, dst, out);
        return n + 1 + base;
    case 8:
        Text_Copy(out, Text_ResolveSubstitution(p->f8, 0));
        if (p->mode == 1) Text_Concat(dst, dst, out);
        return Text_GetLineLength(dst) + 1;
    case 9:
        out[0] = Text_MakeControlCode(0xb);
        out[1] = Text_MakeControlArgument(0xb, (s32)p->f8);
        out[2] = 0;
        if (p->mode == 1) Text_Concat(dst, dst, out);
        return Text_GetLineLength(dst) + 1;
    }
}
