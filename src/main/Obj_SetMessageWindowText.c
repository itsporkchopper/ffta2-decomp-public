#include "types.h"

typedef struct I { u8 pad0[2]; u16 h2; s32 w4; s32 w8; u8 b : 1; } I;
typedef struct O {
    u8 pad0[0x198];
    s32 f198;
    u8 pad19c[0x274 - 0x19c];
    void *f274;
    u8 pad278[0x28c - 0x278];
    s32 f28c;
    s32 f290;
    u8 pad294[0x338 - 0x294];
    void *f338, *f33c, *f340, *f344, *f348, *f34c;
    u32 fl0 : 1;
    u32 fl1 : 1;
    u32 fl2 : 1;
} O;
extern void Obj_ResetWindowTextState(void *p);
extern void Obj_BuildWindowTextPage(O *o, void *sub, s32 a, s32 b, s32 c, s32 d);
extern void Obj_DestroyMessageWindowTextObjects(void);
extern void Obj_BuildNextMessageWindowTextPage(void);
extern void Obj_IsMessageWindowTextRevealComplete(void);
extern void Obj_SetMessageWindowTextVisible(void);
extern void Obj_IsMessageWindowGlyphRevealComplete(void);
extern void Obj_FastForwardMessageText(void);

void Obj_SetMessageWindowText(O *o, I *in, s32 a)
{
    u32 keep = o->fl1;
    Obj_ResetWindowTextState(&o->f274);
    o->f28c = 5;
    o->f274 = o;
    o->f198 = in->w8;
    o->f290 = a;
    o->fl0 = in->b;
    o->fl2 = 1;
    o->fl1 = keep;
    o->f338 = Obj_DestroyMessageWindowTextObjects;
    o->f33c = Obj_BuildNextMessageWindowTextPage;
    o->f340 = Obj_IsMessageWindowTextRevealComplete;
    o->f344 = Obj_SetMessageWindowTextVisible;
    o->f348 = Obj_IsMessageWindowGlyphRevealComplete;
    o->f34c = Obj_FastForwardMessageText;
    Obj_BuildWindowTextPage(o, &o->f274, in->w4, in->h2, 1, 0);
}
