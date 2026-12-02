#include "types.h"
#include "ui_list.h"


typedef struct {
    u8 pad0[0x6c];
    void *selectedEntryRecord;
} Q;

typedef struct Self Self;
struct Self {
    u8 pad0[0x7c];
    UiList *listChild;
    u8 pad80[0x84 - 0x80];
    Q *context;
    u8 pad88[0x1e8 - 0x88];
    void (*refreshCallback)(Self *);
    u8 pad1ec[0x212 - 0x1ec];
    u16 messageId;
};

extern void PartyMenu_RestoreEntryEquipmentSnapshot(void *, s32);
extern void PartyMenu_ApplyBuiltEquipmentSet(Q *);
extern void ItemInfo_RequestRefresh(void);
extern void Sound_PlayMenuHenseiEffect(s32);
extern void PartyMenu_ApplyEquipmentSlotRemoval(Self *, void *);

s32 PartyMenu_ProcessEquipmentConfirmation(Self *self, s32 windowResult) {
    u32 msg[3];
    if (self->messageId == 0xcb74) {
        if (windowResult == 0) {
            PartyMenu_RestoreEntryEquipmentSnapshot(self->context->selectedEntryRecord, 1);
            if (self->refreshCallback != 0) {
                self->refreshCallback(self);
            }
            ItemInfo_RequestRefresh();
            Sound_PlayMenuHenseiEffect(0);
        }
        return 1;
    }
    if (self->messageId == 0xcba0) {
        if (windowResult == 0) {
            if (self->listChild != 0) {
                self->listChild->confirmSoundId = -1;
            }
            PartyMenu_ApplyBuiltEquipmentSet(self->context);
            if (self->refreshCallback != 0) {
                self->refreshCallback(self);
            }
            ItemInfo_RequestRefresh();
            Sound_PlayMenuHenseiEffect(0);
        }
        return 1;
    }
    if (windowResult != 0) {
        return 0;
    }
    msg[1] = 0x8005;
    {
        UiList *listChild = self->listChild;
        s32 selectedRowIndex;
        if (listChild == 0) {
            selectedRowIndex = 0;
        } else {
            selectedRowIndex = listChild->scrollColumn + listChild->cursorColumn + listChild->columnCount * (listChild->scrollRow + listChild->cursorRow);
        }
        msg[2] = selectedRowIndex;
    }
    PartyMenu_ApplyEquipmentSlotRemoval(self, msg);
    return 0;
}
