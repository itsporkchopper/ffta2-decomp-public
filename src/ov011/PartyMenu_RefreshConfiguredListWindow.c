#include "types.h"

typedef struct O O;
struct O {
    u8 pad0[0x24];
    u8 x24[0x7c - 0x24];
    O *p7c;
};

typedef struct {
    u8 pad0[0x7c];
    O *o;
    u8 pad80[0x1d8 - 0x80];
    void (*f1d8)(void *);
    u8 pad1dc[0x1fc - 0x1dc];
    u8 b1fc;
    u8 pad1fd[0x214 - 0x1fd];
    u32 w214;
} Self;

extern s32 PartyMenu_GetEntryMode(void);
extern void UiElements_SetTextBufferHeap8Requested(void *, s32);
extern void UiElements_SetTextBufferSlotBlockCount(void *, s32);
extern void UiElements_RebuildTextBuffers(void *);
extern void UiList_SetScrollAndSelection(void *, s32, u32, s32);
extern void UiObj_SetHitTestEnabled(void *, s32);

void PartyMenu_RefreshConfiguredListWindow(Self *self) {
    if (self->f1d8 != 0) {
        self->f1d8(self);
    }
    if (self->o != 0) {
        if (PartyMenu_GetEntryMode() == 3) {
            O *p = self->o ? self->o->p7c : 0;
            if (p != 0) {
                UiElements_SetTextBufferHeap8Requested(p->x24, 1);
            }
        } else {
            O *p = self->o ? self->o->p7c : 0;
            if (p != 0) {
                UiElements_SetTextBufferHeap8Requested(p->x24, 0);
            }
        }
        {
            O *p = self->o ? self->o->p7c : 0;
            if (p != 0) {
                UiElements_SetTextBufferSlotBlockCount(p->x24, 0x18);
            }
        }
        {
            O *p = self->o ? self->o->p7c : 0;
            if (p != 0) {
                UiElements_RebuildTextBuffers(p->x24);
            }
        }
        UiList_SetScrollAndSelection(self->o, 0, self->w214, 1);
        UiObj_SetHitTestEnabled(self->o, 0);
    }
    self->b1fc = 6;
}
