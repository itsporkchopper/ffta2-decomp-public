#include "types.h"
#pragma opt_lifetimes off
#pragma opt_propagation off
#pragma opt_strength_reduction off
#pragma opt_loop_invariants off

#define U8(p, o) (*(u8 *)((u8 *)(p) + (o)))
#define S8(p, o) (*(s8 *)((u8 *)(p) + (o)))
#define U16(p, o) (*(u16 *)((u8 *)(p) + (o)))
#define S16(p, o) (*(s16 *)((u8 *)(p) + (o)))
#define U32(p, o) (*(u32 *)((u8 *)(p) + (o)))
#define S32(p, o) (*(s32 *)((u8 *)(p) + (o)))
#define PTR(p, o) (*(void **)((u8 *)(p) + (o)))

typedef struct Ent { s32 kind; s16 x; u8 b2a; u8 b2b; } Ent;
typedef struct Y {
    u8 *p0; s16 f4; u8 pad6[2]; void *f8; void *fc; s32 f10; u8 pad14[8]; s32 f1c; u8 cnt;
    u8 pad21[3]; Ent e[16];
    u8 pada4[8]; s16 ac[24];
    u32 own : 1;
} Y;

extern s32 Text_IsControlCode(s32 c);
extern s32 Text_ControlCodeEquals(s32 c, s32 k);
extern s32 Text_GetControlCode(s32 c);
extern u8 Text_GetControlArgument(u8 *p);
extern u8 *Text_ResolveSubstitution(u32 v, s32 *out);
extern u32 Text_GetLineLength(u8 *s);
extern s32 HitRects_InitIndexedStorage(s32 v);
extern s32 FX_ModS32(s32 a, s32 b);
extern u32 *func_020a0c74(void);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern void MI_CpuCopy8(void *src, void *dst, s32 n);
extern void *Mem_AllocSigned(s32 heap, s32 size);
extern void Mem_FreeThunk(void *p);
extern s32 Text_GetLineWidth(void *p, s32 v);
extern void Text_Copy(void *a, void *b);
extern s32 TextObject_CreateWithGlyphUpload(void *p);
extern s32 TextObject_CreateWithLinearGlyphUpload(void *p);
extern void TextObject_SetAllGlyphPaletteOffsetsById(s32 id, s32 v);
extern void TextObject_OffsetGlyphXPositionsById(s32 id, s32 i, s32 d);
extern void TextObject_SetIdArrayPosition(void *ids, s32 n, s32 x, s32 y);
extern void TextObject_TranslateIdArray(void *ids, s32 n, s32 x, s32 y);
extern void HitRects_Add(void *handle, void *rect, u32 flag);
extern void TextObject_SetRevealSoundEnabled(s32 id, s32 v);

typedef struct D {
    s16 x, y;
    s32 z;
    u32 accum;
    u8 *text;
    s32 values[62];
    u8 flags[64];
    u32 extra;
    void *owner;
    u8 dflt;
    u8 pad151;
    u16 max;
    u32 f154;
    u32 f158;
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 b3 : 1;
    u8 b4 : 1;
    u8 pad15c : 3;
    u8 pad15d[3];
} D;
typedef struct IdSlot { u8 pad[0x354]; s16 id; } IdSlot;
typedef struct Q { s32 x0, y0, x1, y1; } Q;

void Obj_BuildWindowTextPage(void *x, Y *y, u8 *s, u32 len, s32 copy, s32 flag)
{
    u8 buf92[0x3e];
    u8 buf54[0x3e];
    D desc;
    Q rect;
    s32 i2c;
    u16 a28;
    u8 n24;
    u8 f20;
    s8 f1c;
    u8 f18;
    s16 f14;
    u8 f10;
    u8 c0;
    s16 id3c;
    s32 out40;
    u8 cnt;
    u8 *p;
    s32 values[62];
    s32 v6;
    s32 r7;
    s32 i;
    i2c = 0;
    a28 = 0;
    n24 = 0;
    f20 = 0;
    f1c = 0;
    f18 = 0;
    f14 = 0;
    f10 = 0;
    p = s;
    v6 = 0;
    c0 = 0;
    goto outer_cond;
outer_body:
    cnt = 0;
    goto inner_cond;
inner_body:
    if (Text_IsControlCode(*p) == 0) goto plain;
    r7 = Text_GetControlArgument(p);
    switch (Text_GetControlCode(*p)) {
    case 2: y->f10 = 2; break;
    case 3: y->f10 = 1; break;
    case 4:
        if (r7 == 0) y->f1c = 0;
        else if (r7 == 1) y->f1c = 1;
        break;
    case 5: v6 = r7; break;
    case 7:
        U32(x, 0x19c) = HitRects_InitIndexedStorage(1);
        U8(y, 0xa4) = (r7 >> 4) + 2;
        U8(y, 0xa5) = FX_ModS32(r7, 0x10);
        f20 = 1;
        f1c = S8(y, 0xa4);
        c0 = (u8)(c0 + 1);
        break;
    case 8:
        if (r7 == 1) U8(y, 0xa7) = U8(y, 0xa4) - f1c;
        f1c = (s8)(f1c - 1);
        c0 = (u8)(c0 + 1);
        goto inner_exit;
    case 10: {
        u8 *t;
        u32 cn;
        out40 = 0;
        t = Text_ResolveSubstitution(r7, &out40);
        if (t == 0) break;
        if (U32(x, 0x198) == 0) U32(x, 0x198) = out40;
        cn = Text_GetLineLength(t);
        i = 0;
        goto c10_cond;
    c10_body: {
            buf92[cnt] = t[i];
            values[cnt] = v6;
            switch (y->f1c) {
            case 0:
                if ((((*func_020a0c74()) << 30) >> 31) == 1) buf54[cnt] = 2;
                else buf54[cnt] = 0;
                break;
            case 1:
                buf54[cnt] = 0;
                break;
            }
            cnt = cnt + 1;
        }
        i++;
    c10_cond:
        if (i < cn) goto c10_body;
        break;
    }
    case 11: goto plain;
    case 12:
        y->e[y->cnt].kind = 12;
        y->e[y->cnt].x = -r7;
        y->e[y->cnt].b2a = i2c;
        y->e[y->cnt].b2b = cnt;
        y->cnt = y->cnt + 1;
        break;
    case 13:
        y->e[y->cnt].kind = 13;
        y->e[y->cnt].x = r7;
        y->e[y->cnt].b2a = i2c;
        y->e[y->cnt].b2b = cnt;
        y->cnt = y->cnt + 1;
        break;
    case 15:
        y->e[y->cnt].kind = 15;
        y->e[y->cnt].x = r7 + 1;
        y->e[y->cnt].b2a = i2c;
        y->e[y->cnt].b2b = cnt;
        y->cnt = y->cnt + 1;
        break;
    case 6:
    case 9:
    case 14:
        if (Text_GetControlCode(*p) == 14) f18 = 1;
        y->e[y->cnt].kind = Text_GetControlCode(*p);
        y->e[y->cnt].x = r7;
        if (cnt == 0) {
            if (i2c == 0) {
                y->e[y->cnt].b2a = 0;
                y->e[y->cnt].b2b = 0;
            } else {
                y->e[y->cnt].b2a = (u8)(i2c - 1);
                y->e[y->cnt].b2b = (u8)(n24 - 1);
            }
        } else {
            y->e[y->cnt].b2a = i2c;
            y->e[y->cnt].b2b = cnt - 1;
        }
        y->cnt = y->cnt + 1;
        break;
    default:
        break;
    }
    p += 2;
    goto inner_cond;
plain:
    buf92[cnt] = *p;
    values[cnt] = v6;
    switch (y->f1c) {
    case 0:
        if ((((*func_020a0c74()) << 30) >> 31) == 1) buf54[cnt] = 2;
        else buf54[cnt] = 0;
        break;
    case 1:
        buf54[cnt] = 0;
        break;
    }
    if (Text_ControlCodeEquals(*p, 11) != 0) {
        cnt = cnt + 1;
        buf92[cnt] = p[1];
        values[cnt] = v6;
        switch (y->f1c) {
        case 0:
            if ((((*func_020a0c74()) << 30) >> 31) == 1) buf54[cnt] = 2;
            else buf54[cnt] = 0;
            break;
        case 1:
            buf54[cnt] = 0;
            break;
        }
    }
    if (Text_IsControlCode(*p) != 0) p++;
    p++;
    cnt = cnt + 1;
inner_cond:
    if (Text_ControlCodeEquals(*p, 0) != 0) goto inner_exit;
    if (Text_ControlCodeEquals(*p, 1) == 0) goto inner_body;
inner_exit:
    if (cnt != 0) {
        s32 j;
        Ent *entries;
        buf92[cnt] = 0;
        n24 = cnt;
        id3c = -1;
        MI_CpuFill8(&desc, 0, 0x160);
        desc.accum = a28;
        desc.b0 = 1;
        desc.dflt = 0x1f;
        desc.b0 = 0;
        desc.max = 0x7fff;
        desc.text = Mem_AllocSigned(3, cnt + 1);
        desc.b1 = 1;
        Text_Copy(desc.text, buf92);
        MI_CpuCopy8(values, desc.values, 0xf8);
        MI_CpuCopy8(buf54, desc.flags, 0x3e);
        desc.extra = U32(x, 0x198);
        j = 0;
        goto accum_cond;
    accum_body:
        a28 = (u16)(a28 + desc.flags[j]);
        j++;
    accum_cond:
        if (j < cnt) goto accum_body;
        desc.owner = x;
        desc.b4 = (u8)flag;
        switch (S32(x, 0xc)) {
        case 0:
            switch (U32(y->p0, 0x35c)) {
            case 0:
            case 2:
                if (U32(y->p0, 0x360) != 0) {
                    f10 = 0x4c;
                    desc.x = 0x40;
                } else {
                    f10 = 0x48;
                    desc.x = 8;
                }
                break;
            case 1:
            case 3:
                f10 = 0x4c;
                desc.x = 0x114 - U16(x, 0x14);
                break;
            default:
                break;
            }
            desc.y = S16(x, 0x12) + 7 + (i2c << 4);
            desc.z = -500;
            id3c = TextObject_CreateWithGlyphUpload(&desc);
            ((IdSlot *)(y->p0 + i2c * 2))->id = id3c;
            TextObject_SetAllGlyphPaletteOffsetsById(id3c, 8);
            break;
        case 1:
            if (((U32(x, 0x270) << 24) >> 31) == 0) {
                f10 = 0x10;
                desc.x = S16(x, 0x10) + 8;
            } else {
                s32 width;
                f10 = 0x10;
                width = Text_GetLineWidth(desc.text, 0);
                desc.x = S16(x, 0x10) + ((s32)(U16(x, 0x14) - width) / 2);
            }
            if (S32(x, 0x1b0) == 0) {
                desc.y = S16(x, 0x12) + 4 + (i2c << 4);
            } else {
                desc.y = S16(x, 0x12) + 13 + (i2c << 4);
            }
            desc.z = -100;
            if (((U32(x, 0x270) << 19) >> 31) != 0) {
                id3c = TextObject_CreateWithLinearGlyphUpload(&desc);
            } else {
                id3c = TextObject_CreateWithGlyphUpload(&desc);
            }
            ((IdSlot *)(y->p0 + i2c * 2))->id = id3c;
            break;
        }
        j = 0;
        entries = y->e;
        goto ent_cond;
    ent_body: {
        Ent *e = &entries[j];
        if (e->kind != 12 && e->kind != 13) goto other;
        if (e->x != 0) {
            s32 n;
            TextObject_OffsetGlyphXPositionsById(((IdSlot *)(y->p0 + i2c * 2))->id, e->b2b, e->x);
            n = j;
            goto shift1_cond;
        shift1_body:
            y->e[n] = y->e[n + 1];
            n++;
        shift1_cond:
            if (n < y->cnt - 1) goto shift1_body;
            j--;
            y->cnt--;
        } else other: if (e->kind == 15 && e->x != 0) {
            s32 n;
            if (e->x == 1) {
                TextObject_OffsetGlyphXPositionsById(((IdSlot *)(y->p0 + i2c * 2))->id, e->b2b, 6);
            }
            n = j;
            goto shift2_cond;
        shift2_body:
            y->e[n] = y->e[n + 1];
            n++;
        shift2_cond:
            if (n < y->cnt - 1) goto shift2_body;
            j--;
            y->cnt--;
        }
        }
        j++;
    ent_cond:
        if (j < y->cnt) goto ent_body;
        if (f20 == 1) {
            y->ac[(u8)(U8(y, 0xa4) - f1c - 1)] = id3c;
            if (((U32(x, 0x270) << 24) >> 31) == 1) {
                if (f14 == 0) {
                    f14 = desc.x;
                } else {
                    TextObject_SetIdArrayPosition(&id3c, 1, f14, desc.y);
                }
            } else {
                TextObject_TranslateIdArray(&id3c, 1, 12, 0);
            }
            TextObject_SetAllGlyphPaletteOffsetsById(id3c, 0);
            if (f1c == 0) f20 = 0;
            if (PTR(x, 0x19c) != 0) {
                rect.x0 = desc.x;
                rect.y0 = desc.y;
                rect.x1 = rect.x0 + U16(x, 0x14) - f10;
                rect.y1 = rect.y0 + 16;
                HitRects_Add(PTR(x, 0x19c), &rect, 1);
            }
        }
    }
    if (Text_ControlCodeEquals(*p, 1) != 0) {
        if (copy != 0) {
            u32 offset = (p + 2) - s;
            if (len != offset) {
                y->f4 = len - offset;
                if (y->own == 0) {
                    y->f8 = p + 2;
                } else {
                    y->f8 = Mem_AllocSigned(3, y->f4);
                    MI_CpuCopy8(p + 2, y->f8, y->f4);
                }
                y->fc = y->f8;
            }
            if (y->own != 0) Mem_FreeThunk(s);
        } else {
            y->fc = p + 2;
            if ((s32)((u8 *)y->fc - (u8 *)y->f8) >= y->f4) {
                if (y->own != 0) Mem_FreeThunk(y->f8);
                y->f8 = 0;
                y->fc = 0;
                y->f4 = 0;
            }
        }
        goto finish;
    } else {
        if (Text_IsControlCode(*p) != 0) p++;
        i2c++;
        p++;
        if (S32(x, 0xc) == 0 && i2c >= c0 + 3) {
            y->f10 = 1;
            if (copy != 0) {
                u32 offset = p - s;
                if (len != offset) {
                    y->f4 = len - offset;
                    if (y->own == 0) {
                        y->f8 = p;
                    } else {
                        y->f8 = Mem_AllocSigned(3, y->f4);
                        MI_CpuCopy8(p, y->f8, y->f4);
                    }
                    y->fc = y->f8;
                }
                if (y->own != 0) Mem_FreeThunk(s);
            } else {
                y->fc = p;
            }
            goto finish;
        }
    }
outer_cond:
    if ((u32)(p - s) <= len) goto outer_body;
finish:
    if (f18 == 0) return;
    switch (U32(x, 0xc)) {
    case 0:
        i = 0;
        goto fina_cond;
    fina_body:
        if (i >= 3) return;
        if (((IdSlot *)(y->p0 + i * 2))->id != -1) TextObject_SetRevealSoundEnabled(((IdSlot *)(y->p0 + i * 2))->id, 0);
        i++;
    fina_cond:
        if (i < i2c + 1) goto fina_body;
        return;
    case 1:
        i = 0;
        goto finb_cond;
    finb_body:
        if (i >= 10) return;
        if (((IdSlot *)(y->p0 + i * 2))->id != -1) TextObject_SetRevealSoundEnabled(((IdSlot *)(y->p0 + i * 2))->id, 0);
        i++;
    finb_cond:
        if (i < i2c + 1) goto finb_body;
    }

}
