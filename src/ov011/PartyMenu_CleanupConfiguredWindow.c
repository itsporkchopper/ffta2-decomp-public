#include "types.h"

typedef struct PartyMenuCleanupChildAccess PartyMenuCleanupChildAccess;
struct PartyMenuCleanupChildAccess {
    u8 pad0[0x24];
    u8 x24[0x7c - 0x24];
    PartyMenuCleanupChildAccess *p7c;
};

typedef struct {
    u8 pad620[0x620];
    s32 f0 : 1;
    s32 f1 : 1;
} PartyMenuCleanupContextAccess;

typedef struct PartyMenuCleanupWindowAccess PartyMenuCleanupWindowAccess;
struct PartyMenuCleanupWindowAccess {
    u8 pad0[0x7c];
    PartyMenuCleanupChildAccess *listChild;
    u32 w80;
    PartyMenuCleanupContextAccess *context;
    u8 pad88[0x1dc - 0x88];
    void (*cleanupCallback)(PartyMenuCleanupWindowAccess *);
};

extern void UiElements_SetTextBufferSlotBlockCount(void *, s32);
extern void UiElements_RebuildTextBuffers(void *);
extern s32 PartyMenu_FreeWindowStorage(PartyMenuCleanupWindowAccess *);

void PartyMenu_CleanupConfiguredWindow(PartyMenuCleanupWindowAccess *self) {
    if (self->listChild != 0) {
        PartyMenuCleanupChildAccess *nestedChild = self->listChild ? self->listChild->p7c : 0;
        if (nestedChild != 0) {
            UiElements_SetTextBufferSlotBlockCount(nestedChild->x24, 0);
        }
        nestedChild = self->listChild ? self->listChild->p7c : 0;
        if (nestedChild != 0) {
            UiElements_RebuildTextBuffers(nestedChild->x24);
        }
    }
    if (self->cleanupCallback != 0) {
        self->cleanupCallback(self);
    }
    PartyMenu_FreeWindowStorage(self);
    self->context->f1 = 0;
}
