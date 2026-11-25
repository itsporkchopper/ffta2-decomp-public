#include "types.h"
#pragma opt_propagation off
#pragma opt_strength_reduction off

typedef struct O {
    u32 f00; u8 pad04[0xc]; u32 f10; u8 pad14[8]; u8 f1c; u8 pad1d; u16 f1e; u8 f20_0 : 1;
} O;
typedef struct Pk { u32 a; u32 acc; u32 z0; u32 z1; u8 b; u8 pad; u16 h; } Pk;

extern s32 Text_IsControlCode(s32 c);
extern s32 Text_ControlCodeEquals(s32 c, s32 k);
extern u32 Text_GetControlArgument(u8 *p);
extern void UiInlineGraphic_DrawQuad(Pk *p);
extern s32 EventMessage_GetTokenAdvance(u8 *p, s32 v);
extern u32 Text_GetGlyphPaletteAddress(void);

#define W(a, v) (*(vu32 *)(a) = (v))
#define PK(v) ((u32)(u16)((s32)((v) << 8) >> 16) << 16)

void Text_DrawEncodedRun(O *o, u32 count, u8 *str, s32 flag)
{
    u32 k;
    s32 sh;
    u32 j;
    u32 A;
    Pk pk;
    u32 B;
    s32 sh2;
    u32 i2;
    u32 j2;
    u32 i;
    u8 acc;
    acc = 0;
    if (o->f20_0 == 1) {
        W(0x4000444, 0);
        W(0x4000470, 0);
        W(0x4000470, 0);
        W(0x4000470, 0x64);
    }
    k = 0;
    if (flag != 0) {
        j = 0;
        i = 0;
        goto cond_a;
    body_a:
        sh = j << 16;
        sh2 = sh + 0x10000;
        if (Text_IsControlCode(str[i]) != 0) {
            if (Text_ControlCodeEquals(str[i], 11) != 0) {
                pk.a = Text_GetControlArgument(str + i);
                pk.b = o->f1c;
                pk.acc = acc;
                pk.z0 = 0;
                pk.z1 = 0;
                pk.h = o->f1e;
                UiInlineGraphic_DrawQuad(&pk);
            }
            acc = acc + EventMessage_GetTokenAdvance(str + i, 0);
            i++;
        } else {
            W(0x40004a8, 0x2b900000 | (o->f00 >> 3));
            W(0x40004a4, 0x1f0000c0 | (o->f1c << 16));
            W(0x40004ac, (Text_GetGlyphPaletteAddress() + (o->f10 << 3)) >> 3);
            W(0x4000480, o->f1e);
            W(0x4000500, 1);
            W(0x4000444, 0);
            W(0x4000470, acc);
            W(0x4000470, 0);
            W(0x4000470, 0);
            if (o->f20_0 == 1) {
                A = PK(sh);
                W(0x4000488, A);
                W(0x400048c, 0x10001);
                W(0x400048c, 0xff9c);
                B = PK(sh2);
                W(0x4000488, B);
                W(0x400048c, 0x110001);
                W(0x400048c, 0xff9c);
                W(0x4000488, B | 0x100);
                W(0x400048c, 0x110011);
                W(0x400048c, 0xff9c);
                W(0x4000488, A | 0x100);
                W(0x400048c, 0xff9c + 0x75);
                W(0x400048c, 0xff9c);
            }
            A = PK(sh);
            B = PK(sh2);
            W(0x4000488, A);
            W(0x400048c, 0);
            W(0x400048c, 0);
            W(0x4000488, B);
            W(0x400048c, 0x100000);
            W(0x400048c, 0);
            W(0x4000488, B | 0x100);
            W(0x400048c, 0x100010);
            W(0x400048c, 0);
            W(0x4000488, A | 0x100);
            W(0x400048c, 0x10);
            W(0x400048c, 0);
            W(0x4000448, 1);
            W(0x4000504, 0);
            acc = acc + EventMessage_GetTokenAdvance(str + i, 0);
            j++;
        }
        k++;
        i++;
    cond_a:
        if (k < count) goto body_a;
    } else {
        W(0x40004a8, 0x2b900000 | (o->f00 >> 3));
        W(0x40004a4, 0x1f0000c0 | (o->f1c << 16));
        W(0x40004ac, (Text_GetGlyphPaletteAddress() + (o->f10 << 3)) >> 3);
        W(0x4000480, o->f1e);
        W(0x4000500, 1);
        j2 = k;
        i2 = k;
        goto cond_b;
    body_b:
        W(0x4000444, 0);
        W(0x4000470, acc);
        W(0x4000470, 0);
        W(0x4000470, 0);
        sh = j2 << 16;
        sh2 = sh + 0x10000;
        if (o->f20_0 == 1) {
            A = PK(sh);
            W(0x4000488, A);
            W(0x400048c, 0x10001);
            W(0x400048c, 0xff9c);
            B = PK(sh2);
            W(0x4000488, B);
            W(0x400048c, 0x110001);
            W(0x400048c, 0xff9c);
            W(0x4000488, B | 0x100);
            W(0x400048c, 0x110011);
            W(0x400048c, 0xff9c);
            W(0x4000488, A | 0x100);
            W(0x400048c, 0xff9c + 0x75);
            W(0x400048c, 0xff9c);
        }
        A = PK(sh);
        B = PK(sh2);
        W(0x4000488, A);
        W(0x400048c, 0);
        W(0x400048c, 0);
        W(0x4000488, B);
        W(0x400048c, 0x100000);
        W(0x400048c, 0);
        W(0x4000488, B | 0x100);
        W(0x400048c, 0x100010);
        W(0x400048c, 0);
        W(0x4000488, A | 0x100);
        W(0x400048c, 0x10);
        W(0x400048c, 0);
        W(0x4000448, 1);
        acc = acc + EventMessage_GetTokenAdvance(str + i2, 0);
        if (Text_IsControlCode(str[i2]) != 0) i2++;
        j2++;
        k++;
        i2++;
    cond_b:
        if (k < count) goto body_b;
        W(0x4000504, 0);
    }
    if (o->f20_0 == 1) W(0x4000448, 1);
}
