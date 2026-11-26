#include "types.h"

typedef struct { u8 pad[0x80]; s32 b0 : 1; s32 b1 : 1; s32 b2 : 1; s32 b3 : 1; s32 b4 : 1; } O;
typedef struct { u16 a[8]; } T;

extern T gNameEntryModeMessageTransitions;
extern u16 gNameEntryModeTextMessageIds[];
extern u16 gNameEntryModeTextElementIds[];
extern u8 *UiElements_BuildFromLayout(u8 *, u32, u32, u8 *);
extern u8 *UiElement_FindById(u8 *, u32);
extern void UiText_SetMessage(u8 *, u32, s32);
extern void UiElement_SetVisibleWithChildren(u8 *, u8);
extern void UiObj_SetRect(O *, s32, s32, s32, s32);
extern void UiObj_ConfigureTransitions(O *, T *);
extern void UiObj_ShowTree(O *);
extern void UiObj_HideTree(O *);
extern void UiObj_Destroy(O *);
extern s32 Stub_ReturnZero(O *, s32);

s32 NameEntry_HandleModeTextWindowMessage(O *self, u32 *msg) {
    switch (msg[0]) {
    case 1: {
        u8 *x;
        T t;
        u32 id;
        s32 i;
        *((u8 *)self + 0x84) = msg[1];
        id = msg[2];
        x = self ? UiElements_BuildFromLayout((u8 *)self + 0x24, id, 9, (u8 *)self) : 0;
        UiText_SetMessage(UiElement_FindById((u8 *)self + 0x24, 0), gNameEntryModeTextMessageIds[*((u8 *)self + 0x84)], 0);
        i = 0;
        goto cond;
    body:
        UiElement_SetVisibleWithChildren(UiElement_FindById((u8 *)self + 0x24, gNameEntryModeTextElementIds[i]), *((u8 *)self + 0x84) == i);
        i++;
    cond:
        if (i < 2) goto body;
        *(u32 *)((u8 *)self + 0x80) = 0;
        UiObj_SetRect(self, *(s16 *)(x + 4), *(s16 *)(x + 6), *(u16 *)(x + 8), *(u16 *)(x + 0xa));
        t = gNameEntryModeMessageTransitions;
        UiObj_ConfigureTransitions(self, &t);
        UiObj_ShowTree(self);
        if (self != 0) *(u32 *)((u8 *)self + 0x70) = 0x4a38;
        break;
    }
    case 5:
        self->b0 = 1;
        break;
    case 8:
        if (self->b1) {
            UiObj_HideTree(self);
            self->b1 = 0;
        }
        break;
    case 6:
        self->b3 = 1;
        if (self->b4) UiObj_Destroy(self);
        break;
    default:
        return Stub_ReturnZero(self, 0);
    }
    return 0;
}
