#pragma opt_rotateloops off
#include "types.h"
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_loop_invariants off
extern void *Mem_AllocByCategory(s32 n, s32 i);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern void MI_CpuCopy8(void *s, void *d, s32 n);
extern s32 Text_GetGlyphTable(void);
extern void Text_CopyEncodedGlyphToTiles(u32 c, u8 *buf, s32 a, u32 b);
extern s32 Text_IsControlCode(u32 c);
extern u32 Text_GetControlArgument(u8 *p);
extern u32 Text_GetControlCode(u32 c);
extern s32 EventMessage_GetTokenAdvance(u8 *p, s32 v);
extern void Text_QueueFontPaletteEntryUpload(s32 v);
extern u32 SubBgChar_AllocTiles(s32 a, s32 b);
extern void TransferQueue_PushAndFree(s32 a, s32 b, void *c, s32 d);
extern void TransferQueue_Push(s32 a, s32 b, void *c, s32 d);
typedef struct { u8 n; u8 pad[3]; u32 a[1]; } G;
typedef struct { u8 tmp[9]; u8 dst[0x80]; u8 src[0x80]; } B;
void Obj_BuildAndUploadTileTextGraphics(u8 *o, u8 p1, u8 p2, u8 *p3, u8 *p5)
{
    signed long r4;
    signed long r4a;
    u8 *ip;
    s32 r5;
    s32 r6;
    u8 *r7;
    s32 r8;
    s32 r3;
    s32 w4;
    u8 *buf;
    s32 sp24;
    s32 sp20;
    G *g;
    s32 sp18;
    s32 sp14;
    s32 a;
    s32 b;
    s32 v8;
    u8 tmp[9];
    u8 src[0x80];
    u8 dst[0x80];
    w4 = o[0x370] << 2;
    *(s32 *)(o + 0x38c) = w4 * (o[0x371] << 3);
    if (p5 == 0) {
        buf = Mem_AllocByCategory(*(s32 *)(o + 0x38c) * 2, 0);
        *(u8 **)(o + 0x390) = buf;
        MI_CpuFill8(buf, 0, *(s32 *)(o + 0x38c));
        r7 = (u8 *)((u32)buf + (u32)*(s32 *)(o + 0x38c));
        MI_CpuFill8(r7, 0, *(s32 *)(o + 0x38c));
        sp20 = Text_GetGlyphTable();
        r6 = *(s16 *)(o + 0x12) & 7;
        if (r6 < 4) v8 = r6 * w4;
        else v8 = (r6 - 8) * w4;
        g = (G *)(o + 0x274);
        sp24 = *(s16 *)(o + 0x10) & 7;
        r5 = 0;
        goto cond;
body:
        if (Text_IsControlCode(p3[r5]) == 0) goto plain;
        r4 = Text_GetControlArgument(p3 + r5);
        switch (Text_GetControlCode(p3[r5])) {
        default:
            r5++;
            break;
        case 12:
            sp24 -= (u32)r4;
            r5++;
            break;
        case 13:
            sp24 += (u32)r4;
            r5++;
            break;
        case 15:
            if (r4 == 0) sp24 += 6u;
            r5++;
            break;
        }
        goto next;
plain:
        Text_CopyEncodedGlyphToTiles(p3[r5], src, sp20, ((u32 *)((u8 *)g + 4))[r5] & 0xff);
        r6 = 0;
        goto c1;
b1:
        r4a = r6 << 3;
        if (r6 < 8) {
            a = r6 << 2;
            MI_CpuCopy8(&src[a], &dst[r4a], 4);
            MI_CpuCopy8(&src[a + 0x20], &dst[r4a + 4], 4);
        } else {
            b = (r6 - 8) << 2;
            MI_CpuCopy8(&src[b + 0x40], &dst[r4a], 4);
            MI_CpuCopy8(&src[b + 0x60], &dst[r4a + 4], 4);
        }
        r6++;
c1:
        if (r6 < 16) goto b1;
        r6 = 0;
        goto c2;
b2:
        r8 = v8 + r6 * w4 + (sp24 >> 1);
        if (r8 < 0) {
            r8 = 0;
        } else if ((u32)r8 >= *(u32 *)(o + 0x38c)) {
            goto done;
        }
        if ((sp24 & 1) == 0) {
            r3 = 0;
            ip = r7 + r8;
            goto c3;
b3:
            {
                u8 lr = dst[(u32)(r3 + r6 * 8)];
                u8 q = ip[r3];
                if ((u32)(r8 + r3) >= *(u32 *)(o + 0x38c)) goto n2;
                if ((lr & 3) && !(q & 0xf)) q = (u8)(q & 0xf0) | (lr & 0xf);
                if ((lr & 0x30) && !(q & 0xf0)) q = (u8)((q & 0xf) | (lr & 0xf0));
                ip[r3] = q;
                r3++;
            }
c3:
            if (!(r3 < 8)) goto n2; goto b3;
        } else {
            MI_CpuFill8(tmp, 0, 9);
            ip = r7 + r8;
            tmp[0] = r7[r8] & 0xf;
            r3 = 0;
            goto c4;
b4:
            {
                u8 t1 = dst[(u32)(r3 + r6 * 8)];
                tmp[r3] = tmp[r3] | (u8)((t1 & 0xf) << 4);
                r3++;
                tmp[r3] = (s32)(t1 & 0xf0) >> 4;
            }
c4:
            if (r3 < 8) goto b4;
            r3 = 0;
            goto c5;
b5:
            {
                u8 lr = tmp[r3];
                u8 q = ip[r3];
                if ((u32)(r8 + r3) >= *(u32 *)(o + 0x38c)) goto n2;
                if ((lr & 3) && !(q & 0xf)) q = (u8)(q & 0xf0) | (lr & 0xf);
                if ((lr & 0x30) && !(q & 0xf0)) q = (u8)((q & 0xf) | (lr & 0xf0));
                ip[r3] = q;
                r3++;
            }
c5:
            if (r3 < 9) goto b5;
        }
n2:
        r6++;
c2:
        if (r6 < 16) goto b2;
done:
        sp24 += (u32)EventMessage_GetTokenAdvance(p3 + r5, 0) - (u32)p1;
next:
        r5++;
cond:
        if (r5 < g->n) goto body;
        r4 = 0;
        goto c6;
b6:
        r5 = 0;
        goto c7;
b7:
        r6 = 0;
        goto c8;
b8:
        *(u32 *)(buf + (((o[0x370] * r4 + r5) << 5) + (r6 << 2))) =
            *(u32 *)(r7 + (r6 * w4 + ((r5 << 2) + ((r4 * w4) << 3))));
        r6++;
c8:
        if (r6 < 8) goto b8;
        r5++;
c7:
        if (r5 < o[0x370]) goto b7;
        r4++;
c6:
        if (r4 < o[0x371]) goto b6;
    }
    Text_QueueFontPaletteEntryUpload(*(s32 *)(o + 0x384));
    switch (*(u32 *)(o + 0x388)) {
    case 0: sp18 = 0x18; break;
    case 1: sp18 = 0x19; break;
    case 2: sp18 = 0x1a; break;
    case 3: sp18 = 0x1b; break;
    }
    r4 = 0;
    goto c9;
b9:
    {
        u16 *h = Mem_AllocByCategory(0xf8, 0);
        h[0] = SubBgChar_AllocTiles(*(s32 *)(o + 0x388), o[0x370]);
        *(u16 *)(o + r4 * 2 + 0x37c) = h[0];
        h[0] = h[0] | ((u32)(*(s32 *)(o + 0x384) >> 2) << 12);
        r5 = 1;
        goto c10;
b10:
        h[r5] = h[r5 - 1] + 1;
        r5++;
c10:
        if (r5 < o[0x370]) goto b10;
        TransferQueue_PushAndFree(sp18, *(s32 *)(o + r4 * 4 + 0x374), h, o[0x370] << 1);
        r4++;
    }
c9:
    if (r4 < o[0x371]) goto b9;
    switch (*(u32 *)(o + 0x388)) {
    case 0: sp14 = 0x14; break;
    case 1: sp14 = 0x15; break;
    case 2: sp14 = 0x16; break;
    case 3: sp14 = 0x17; break;
    }
    if (p5 != 0) {
        r4 = 0;
        goto c11;
b11:
        {
            s32 ww = o[0x370];
            TransferQueue_Push(sp14, *(u16 *)(o + r4 * 2 + 0x37c) << 5, p5 + ((r4 * ww) << 5), ww << 5);
            r4++;
        }
c11:
        if (r4 < o[0x371]) goto b11;
        *(u8 **)(o + 0x380) = (u8 *)((u32)p5 + (((o[0x371] - 1u) * o[0x370]) << 5));
        return;
    }
    TransferQueue_PushAndFree(sp14, *(u16 *)(o + 0x37c) << 5, buf, o[0x370] << 5);
    r4 = 1;
    goto c12;
b12:
    {
        s32 ww = o[0x370];
        TransferQueue_Push(sp14, *(u16 *)(o + r4 * 2 + 0x37c) << 5, buf + ((r4 * ww) << 5), ww << 5);
        r4++;
    }
c12:
    if (r4 < o[0x371]) goto b12;
    *(u8 **)(o + 0x380) = (u8 *)((u32)buf + (((o[0x371] - 1u) * o[0x370]) << 5));
}
