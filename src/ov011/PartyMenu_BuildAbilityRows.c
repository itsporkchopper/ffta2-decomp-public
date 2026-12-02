#pragma opt_lifetimes off
#include "types.h"

typedef struct {
    u32 labelText;
    u16 abilityId;
    u16 entryIndex;
    u32 progressDivisor : 8;
    u32 progressPercent : 8;
    u32 progressHighBitSet : 1;
    u32 b17 : 1;
    u32 b18 : 1;
} PartyMenuAbilityDisplayRowAccess;

typedef struct {
    u16 abilityId;
    u16 entryIndex;
    u8 b4;
    u8 pad5 : 4;
    u8 f4 : 1;
    u8 f5 : 1;
    u8 pad6[2];
} PartyMenuAbilitySourceRowAccess;

typedef union {
    u32 w;
    struct {
        s32 abilityGroupId : 8;
        u32 mid : 8;
        u32 pad16 : 8;
        u32 b24 : 1;
        u32 b25 : 1;
    } b;
} PartyMenuAbilityQueryBits;

typedef struct {
    u8 pad0[0x5ec];
    u16 viewCode;
} PartyMenuAbilityContextAccess;

typedef struct {
    u8 pad0[0x84];
    PartyMenuAbilityContextAccess *context;
    u8 pad88[0x208 - 0x88];
    u32 abilityListMode;
    u8 pad20c[0x218 - 0x20c];
    u8 *rowStorage;
} PartyMenuAbilityWindowAccess;

extern u8 *PartyMenu_GetSelectedEntry(PartyMenuAbilityWindowAccess *);
extern void MI_CpuFill8(void *, s32, s32);
extern u32 Unit_GetProperty(u8 *, s32);
extern void *Mem_AllocFromHeap(s32, s32, s32, s32);
extern u16 Unit_BuildAbilityRows(s32, void *, u8 *, PartyMenuAbilityQueryBits *);
extern u32 Msg_GetString(u16, s32, s32);
extern u8 *Unit_GetAbilityProgressPointer(u8 *, u16, u16, u8, s32 *, s32, s32);
extern void Mem_Free(void *);

u16 PartyMenu_BuildAbilityRows(PartyMenuAbilityWindowAccess *self, u8 abilityGroupId, u16 *outMessageId, s32 *outSelectionIndex) {
    PartyMenuAbilityQueryBits query;
    s32 progressDivisor;
    void *sourceRows;
    u16 messageId;
    u32 selectedAbilityId;
    u8 *rowStorage;
    PartyMenuAbilitySourceRowAccess *sourceRow;
    PartyMenuAbilityDisplayRowAccess *displayRow;
    u8 *unit;
    u16 i;
    u16 rowCount;
    u8 *progressByte;
    u16 abilityId;
    u16 entryIndex;
    unit = PartyMenu_GetSelectedEntry(self);
    selectedAbilityId = 0;
    MI_CpuFill8(&query, selectedAbilityId, 4);
    query.b.b24 = 0;
    query.b.b25 = 0;
    query.b.mid = 5;
    switch (self->abilityListMode - 0x60) {
    default:
    case 0:
    case 1:
    case 2:
    case 5:
        query.b.abilityGroupId = abilityGroupId;
        messageId = query.b.abilityGroupId + 0x7d0;
        break;
    case 3:
        query.w |= 0x14000000;
        selectedAbilityId = (u16)Unit_GetProperty(unit, 0x28);
        messageId = selectedAbilityId + 0xbb8;
        break;
    case 4:
        query.w |= 0x18000000;
        selectedAbilityId = (u16)Unit_GetProperty(unit, 0x29);
        messageId = selectedAbilityId + 0xbb8;
        break;
    }
    sourceRows = Mem_AllocFromHeap(5, 0x200, 2, 1);
    rowCount = Unit_BuildAbilityRows(0x3f, sourceRows, unit, &query);
    rowStorage = self->rowStorage;
    displayRow = (PartyMenuAbilityDisplayRowAccess *)(rowStorage + 0x84);
    sourceRow = (PartyMenuAbilitySourceRowAccess *)sourceRows;
    MI_CpuFill8(displayRow, 0, 0x300);
    if (self->context->viewCode == 0x10) {
        displayRow->abilityId = 0;
        displayRow->entryIndex = 0;
        displayRow->labelText = Msg_GetString(0x23d8, 0, 0);
        displayRow->progressDivisor = 0;
        displayRow->b17 = 1;
        displayRow->b18 = 0;
        displayRow++;
    }
    i = 0;
    goto cond;
body: {
        displayRow->abilityId = sourceRow->abilityId;
        displayRow->entryIndex = sourceRow->entryIndex;
        displayRow->labelText = Msg_GetString(displayRow->abilityId + 0xbb8, 0, 0);
        entryIndex = displayRow->entryIndex;
        abilityId = displayRow->abilityId;
        progressByte = Unit_GetAbilityProgressPointer(unit, abilityId, entryIndex, Unit_GetProperty(unit, 6), &progressDivisor, 0, 1);
        displayRow->progressDivisor = progressDivisor;
        displayRow->b17 = sourceRow->f4;
        displayRow->b18 = sourceRow->f5;
        if (progressByte != 0) {
            s32 progressValue = *progressByte;
            if (progressValue & 0x80) {
                displayRow->progressHighBitSet = 1;
                displayRow->progressPercent = 100;
            } else {
                displayRow->progressPercent = ((progressValue & 0x7f) * 100) / progressDivisor;
            }
        }
        i++;
        sourceRow++;
        displayRow++;
    }
cond:
    if (i < rowCount) goto body;
    Mem_Free(sourceRows);
    if (outMessageId != 0) {
        *outMessageId = messageId;
    }
    if (self->context->viewCode == 0x10) {
        if (selectedAbilityId != 0) {
            ((PartyMenuAbilityDisplayRowAccess *)(rowStorage + 0x84))->b17 = 0;
            if (outSelectionIndex != 0) {
                s32 j;
                *outSelectionIndex = i = 0;
                goto c2;
            b2:
                j = i + 1;
                if (selectedAbilityId == ((PartyMenuAbilityDisplayRowAccess *)(rowStorage + 0x84))[j].abilityId) {
                    *outSelectionIndex = j;
                    goto end;
                }
                i = j;
            c2:
                if (i < rowCount) goto b2;
            }
        }
    end:
        rowCount++;
    }
    return rowCount;
}
#pragma opt_lifetimes reset
