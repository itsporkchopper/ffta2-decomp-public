#include "types.h"

typedef struct {
    u8 pad[0x30];
    u16 h30;
} T;

typedef struct {
    u8 pad[0x24];
    u8 f24[0x5c];
    u32 f80;
    u8 pad84;
    u8 b85;
} O;

extern T gUiWindowUnitFaceTextVariantElementIds[];

extern void *UiElement_FindById(void *p, s32 v);
extern void UiText_Clear(void *p);
extern void UiWindow_ClearUnitFaceTexture(void *o);

#pragma opt_propagation off
void UiWindow_ClearFaceAndText(O *o)
{
    T *t;
    if (o == 0) {
        return;
    }
    t = &gUiWindowUnitFaceTextVariantElementIds[o->b85];
    UiText_Clear(UiElement_FindById(o->f24, t->h30));
    UiWindow_ClearUnitFaceTexture(o);
    o->f80 = 0;
}
