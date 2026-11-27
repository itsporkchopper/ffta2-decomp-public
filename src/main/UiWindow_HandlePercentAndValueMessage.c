#include "types.h"

typedef struct Rec {
    u8 pad0[4];
    s16 f4;
    s16 f6;
    u16 f8;
    u16 fa;
    s16 fc;
} Rec;

typedef struct Tbl {
    u16 h[8];
} Tbl;

typedef struct Obj {
    u8 pad0[0x24];
    u8 f24[0x58];
    u8 f7c;
    u8 f7d;
    u16 f7e;
    s16 f80;
} Obj;

typedef struct Gl {
    u8 pad[0x20];
    Obj *f20;
} Gl;

extern Gl gUiWindows;
extern void *gUiWindowSharedStatusLayoutResource;
extern Tbl gUiWindowPercentAndValueTransitions;

extern Rec *UiElements_BuildFromLayout(void *p, void *g, s32 n, Obj *o);
extern Rec *UiElement_FindById(void *p, s32 n);
extern void UiObj_SetRect(Obj *o, s32 a, s32 b, s32 c, s32 d);
extern void UiObj_ConfigureTransitions(Obj *o, void *t);
extern s32 Stub_ReturnZero(Obj *o, s32 a);

s32 UiWindow_HandlePercentAndValueMessage(Obj *self, s32 *msg)
{
    Rec *r;
    Rec *a;
    Rec *b;
    Tbl t;
    void *g;

    switch (*msg) {
    case 1:
        g = gUiWindowSharedStatusLayoutResource;
        if (self == 0) {
            r = 0;
        } else {
            r = UiElements_BuildFromLayout(self->f24, g, 3, self);
        }
        gUiWindows.f20 = self;
        self->f7d = 0;
        self->f7e = 0;
        a = UiElement_FindById(self->f24, 0xe);
        b = UiElement_FindById(self->f24, 0xb);
        self->f80 = b->fc - a->fc;
        UiObj_SetRect(self, r->f4, r->f6, r->f8, r->fa);
        t = gUiWindowPercentAndValueTransitions;
        UiObj_ConfigureTransitions(self, &t);
        break;
    case 3:
        self->f7c = 3;
        break;
    case 5:
        self->f7c = 4;
        break;
    case 4:
        self->f7c = 5;
        break;
    case 6:
        self->f7c = 6;
        break;
    case 2:
        gUiWindows.f20 = 0;
        break;
    default:
        return Stub_ReturnZero(self, 0);
    }
    return 0;
}
