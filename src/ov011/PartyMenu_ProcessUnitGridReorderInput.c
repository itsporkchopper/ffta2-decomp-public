#pragma opt_lifetimes off
#include "pad.h"
#include "party_menu.h"

typedef struct {
    u8 pad0[0x6e];
    u8 tileX;
    u8 tileY;
} PartyMenuEntryAccess;

extern u32 Touch_GetFlags(void);
extern s32 Touch_GetPos(u8 *, u8 *);
extern s32 UiTextPanel_GetTouchStateById(s32);
extern s32 HitRects_HasOtherHitAt(s32, s32, s32);
extern void MapCursor_GetScreenPosition(s16 *, s16 *);
extern void Sound_PlayMenuEffect(s32);
extern void PartyMenu_SetEntrySpriteAlpha(struct PartyMenuUnitEntry *entry, u32 alpha);
extern void MenuUnitSprite_UpdateWorldPositionFromTile(PartyMenuEntryAccess *);
extern void MapCursor_SetMode(s32);
extern void MapCursor_SetTilePosition(s32, s32);
extern void Sound_PlayMenuHenseiEffect(s32);
extern void PartyMenu_RepackUnitGridEntries(PartyMenuContext *);
extern void MapCursor_GetTilePosition(s16 *, s32, s16 *);

static inline s32 hit(s32 x, s32 y, s32 left, s32 top, s32 right, s32 bottom)
{
    if (x < left || x > right) return 0;
    if (y < top || y > bottom) return 0;
    return 1;
}
s32 PartyMenu_ProcessUnitGridReorderInput(PartyMenuContext *self) {
    PartyMenuEntryAccess *selectedEntryRecord = (PartyMenuEntryAccess *)self->selectedEntry;
    u32 pressedInputBits = Pad_GetPressed();
    u32 touchFlags = Touch_GetFlags();
    PartyMenuEntryAccess *entryRecord;
    s32 i;
    s32 k;
    s32 left;
    s32 right;
    s32 top;
    s32 bottom;
    s16 tileX;
    s16 tileY;
    s16 screenX;
    s16 screenY;
    u8 touchCoordinatesYX[2];
    if (selectedEntryRecord == 0) {
        return 2;
    }
    if (touchFlags & 2) {
        if (Touch_GetPos(&touchCoordinatesYX[1], &touchCoordinatesYX[0]) != 0) {
            if (UiTextPanel_GetTouchStateById(0x26) == 3) {
                pressedInputBits = 2;
            } else if (HitRects_HasOtherHitAt(0, touchCoordinatesYX[1], touchCoordinatesYX[0]) == 0) {
                MapCursor_GetScreenPosition(&screenX, &screenY);
                left = screenX - 0x10;
                top = screenY - 8;
                right = left + 0x20;
                bottom = top + 0x10;
                if (hit(touchCoordinatesYX[1], touchCoordinatesYX[0], left, top, right, bottom)) {
                    pressedInputBits = 1;
                }
            }
        }
    }
    if (pressedInputBits & 2) {
        Sound_PlayMenuEffect(4);
        PartyMenu_SetEntrySpriteAlpha((struct PartyMenuUnitEntry *)selectedEntryRecord, 0x1f);
        i = 0;
        goto c1;
    b1:
        entryRecord = (PartyMenuEntryAccess *)self->entries[i];
        entryRecord->tileX = i % 6;
        entryRecord->tileY = (i / 6) * 2 + 2;
        MenuUnitSprite_UpdateWorldPositionFromTile(entryRecord);
        i++;
    c1:
        if (i < self->entryCount) goto b1;
        MapCursor_SetMode(4);
        MapCursor_SetTilePosition(((PartyMenuEntryAccess *)self->selectedEntry)->tileX, ((PartyMenuEntryAccess *)self->selectedEntry)->tileY);
        return 2;
    } else if (pressedInputBits & 1) {
        PartyMenu_SetEntrySpriteAlpha((struct PartyMenuUnitEntry *)selectedEntryRecord, 0x1f);
        Sound_PlayMenuHenseiEffect(3);
        PartyMenu_RepackUnitGridEntries(self);
        return 1;
    } else {
        PartyMenuEntryAccess *entryRecord;
        MapCursor_GetTilePosition(&tileX, 0, &tileY);
        selectedEntryRecord->tileX = tileX;
        selectedEntryRecord->tileY = tileY;
        MenuUnitSprite_UpdateWorldPositionFromTile(selectedEntryRecord);
        PartyMenu_SetEntrySpriteAlpha((struct PartyMenuUnitEntry *)selectedEntryRecord, 0x10);
        k = 0;
        i = k;
        goto c2;
    b2:
        entryRecord = (PartyMenuEntryAccess *)self->entries[i];
        if (entryRecord == selectedEntryRecord) {
            i++;
            goto c2;
        }
        {
            u8 slotTileX = k % 6;
            u8 slotTileY = (k / 6) * 2 + 2;
            k++;
            if (tileX == slotTileX && tileY == slotTileY) goto c2;
            entryRecord->tileX = slotTileX;
            entryRecord->tileY = slotTileY;
        }
        MenuUnitSprite_UpdateWorldPositionFromTile(entryRecord);
        i++;
    c2:
        if (i < self->entryCount) goto b2;
        return 0;
    }
}
