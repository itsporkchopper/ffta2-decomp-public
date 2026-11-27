#include "types.h"

typedef struct { u8 pad[8]; u32 lo : 8; u32 mid : 14; u32 b : 1; } Q;
typedef struct { u8 pad[0x85]; u8 f85; u8 f86; u8 pad2[0x3]; u16 f8a; u8 pad3[0x8]; s32 f94; s32 b0 : 1; s32 b1 : 1; } O;
typedef struct { u16 a[8]; } Row;

extern Row (gNameEntryFirstKeyboardLayoutMessageBases)[];
extern Q *UiElement_FindById(u8 *, s32);
extern void UiText_SetMessage(Q *, u32, s32);
extern void Msg_GetString(u32, u8 *, u8 *);

s32 NameEntry_PrepareKeyboardCell(O *self, u8 *obj, s32 unused, s32 val) {
    s32 f;
    Q *q;
    u32 sum;
    f = 0;
    if (self->b0 != 0 || val != self->f94) f = 1;
    q = UiElement_FindById(obj, 1);
    q->b = f;
    f = 0;
    if (self->b0 == 0) f = val == self->f94;
    q = UiElement_FindById(obj, 2);
    q->b = f;
    q = UiElement_FindById(obj, 3);
    sum = (u16)((u32)val + gNameEntryFirstKeyboardLayoutMessageBases[self->f85].a[self->f86]);
    if (self->b1 != 0) {
        UiText_SetMessage(q, sum, 0);
        if (val == self->f8a - 1) self->b1 = 0;
    } else {
        Msg_GetString(sum, (u8 *)q + 0x20, (u8 *)q + 0x1c);
    }
    return 1;
}
