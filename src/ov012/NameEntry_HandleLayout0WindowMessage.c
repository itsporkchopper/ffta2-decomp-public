#include "types.h"

typedef struct { u8 pad[0x80]; s32 b0 : 1; s32 b1 : 1; s32 b2 : 1; s32 b3 : 1; s32 b4 : 1; } NameEntryLayout0WindowView;
typedef struct { u16 descriptorStorage[8]; } NameEntryTransitionStorage;

extern NameEntryTransitionStorage gNameEntryLayout0WindowTransitionPreset;
extern u8 *UiElements_BuildFromLayout(u8 *, u32, u32, u8 *);
extern void UiObj_SetRect(NameEntryLayout0WindowView *, s32, s32, s32, s32);
extern void UiObj_ConfigureTransitions(NameEntryLayout0WindowView *, NameEntryTransitionStorage *);
extern void UiObj_ShowTree(NameEntryLayout0WindowView *);
extern void UiObj_HideTree(NameEntryLayout0WindowView *);
extern void UiObj_Destroy(NameEntryLayout0WindowView *);
extern s32 Stub_ReturnZero(NameEntryLayout0WindowView *, s32);

s32 NameEntry_HandleLayout0WindowMessage(NameEntryLayout0WindowView *self, u32 *msg) {
    switch (msg[0]) {
    case 1: {
        u8 *layoutRect;
        NameEntryTransitionStorage transitions;
        u32 layoutResourceId;
        *((u8 *)self + 0x84) = msg[1];
        layoutResourceId = msg[2];
        layoutRect = self ? UiElements_BuildFromLayout((u8 *)self + 0x24, layoutResourceId, 0, (u8 *)self) : 0;
        *(u32 *)((u8 *)self + 0x80) = 0;
        UiObj_SetRect(self, *(s16 *)(layoutRect + 4), *(s16 *)(layoutRect + 6), *(u16 *)(layoutRect + 8), *(u16 *)(layoutRect + 0xa));
        transitions = gNameEntryLayout0WindowTransitionPreset;
        UiObj_ConfigureTransitions(self, &transitions);
        UiObj_ShowTree(self);
        if (self != 0) *(u32 *)((u8 *)self + 0x70) = 0x55f0;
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
