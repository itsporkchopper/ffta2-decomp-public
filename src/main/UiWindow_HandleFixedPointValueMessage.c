#include "types.h"

typedef struct Rec {
    u8 pad0[4];
    s16 f4;
    s16 f6;
    u16 f8;
    u16 fa;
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
} Obj;

typedef struct Gl {
    u8 pad[0x18];
    Obj *f18;
} Gl;

extern Gl gUiWindows;
extern void *gUiWindowSharedStatusLayoutResource;
extern Tbl gUiWindowFixedPointValueTransitionPreset;

extern Rec *UiElements_BuildFromLayout(void *p, void *g, s32 n, Obj *o);
extern void UiObj_SetRect(Obj *o, s32 a, s32 b, s32 c, s32 d);
extern void UiObj_ConfigureTransitions(Obj *o, void *t);
extern s32 Stub_ReturnZero(Obj *o, s32 a);

s32 UiWindow_HandleFixedPointValueMessage(Obj *self, s32 *msg)
{
    Rec *r;
    Tbl t;
    void *g;

    switch (*msg) {
    case 1:
        g = gUiWindowSharedStatusLayoutResource;
        if (self == 0) {
            r = 0;
        } else {
            r = UiElements_BuildFromLayout(self->f24, g, 6, self);
        }
        gUiWindows.f18 = self;
        self->f7e = 0;
        UiObj_SetRect(self, r->f4, r->f6, r->f8, r->fa);
        t = gUiWindowFixedPointValueTransitionPreset;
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
        gUiWindows.f18 = 0;
        break;
    default:
        return Stub_ReturnZero(self, 0);
    }
    return 0;
}
