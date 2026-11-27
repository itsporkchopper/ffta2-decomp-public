#pragma opt_propagation off
#include "types.h"
typedef struct {
    u8 choiceEnabled : 1;
    u8 choiceType : 7;
    u8 choiceKey;
    u16 timedMessageId;
    u16 referencedEntryId;
} MenuWidgetPackedChoiceAvailabilityRecord;
extern const u8 gMenuWidgetPackedChoiceKeyByTypePrefix[];
extern u32 MenuWidget_HasTextContentMatchingFilter(u32 filterMask);
extern u32 MenuWidget_HasEntryMatchingFilter(u32 filterFlags);
extern u32 MenuWidget_CollectFilteredEntryIdsThunk(u32 filterFlags, void *entryIdsOut, u32 maxCount);
extern u32 MenuWidget_CollectFilteredMessageImageIdsThunk(u32 filterMask, void *messageImageIdsOut, u32 maxCount);
extern u32 MenuWidget_IsTypeFourMessageImage(u32 messageImageId);
extern u32 MenuWidget_IsMessageImageFlagSet(u32 messageImageId);

u32 MenuWidget_BuildPackedChoiceAvailabilityRecord(u8 choiceType, MenuWidgetPackedChoiceAvailabilityRecord *availabilityRecord)
{
    u8 buf[0x84];
    u32 messageImageCount;
    u8 *messageImageIds;
    u32 typeCheckIndex;
    u8 *flagCheckIds;
    u32 flagCheckIndex;

    availabilityRecord->choiceEnabled = 0;
    availabilityRecord->choiceType = choiceType;
    availabilityRecord->choiceKey = gMenuWidgetPackedChoiceKeyByTypePrefix[choiceType];
    availabilityRecord->referencedEntryId = 0xffff;
    switch (choiceType) {
    case 0:
        if (MenuWidget_HasTextContentMatchingFilter(3) == 0) {
            availabilityRecord->timedMessageId = 0xafdb;
        } else {
            availabilityRecord->timedMessageId = 0xafda;
            availabilityRecord->choiceEnabled = 1;
        }
        break;
    case 1:
        if (MenuWidget_HasEntryMatchingFilter(0x20030) == 0) {
            availabilityRecord->timedMessageId = 0xafdd;
        } else {
            availabilityRecord->timedMessageId = 0xafdc;
            availabilityRecord->choiceEnabled = 1;
        }
        break;
    case 2:
        if (MenuWidget_HasEntryMatchingFilter(0x2100) == 0) {
            availabilityRecord->timedMessageId = 0xafe1;
        } else {
            availabilityRecord->timedMessageId = 0xafe0;
            availabilityRecord->choiceEnabled = 1;
        }
        break;
    case 3:
        if (MenuWidget_CollectFilteredEntryIdsThunk(0x4002100, buf, 1) != 0) {
            availabilityRecord->timedMessageId = 0xafdf;
            availabilityRecord->choiceEnabled = 1;
            availabilityRecord->referencedEntryId = *(u16 *)buf;
        } else if (MenuWidget_HasEntryMatchingFilter(0x40) != 0) {
            availabilityRecord->timedMessageId = 0xafde;
            availabilityRecord->choiceEnabled = 1;
        } else {
            return 0;
        }
        break;
    case 4:
        messageImageCount = MenuWidget_CollectFilteredMessageImageIdsThunk(3, buf + 2, 0x80);
        if (messageImageCount == 0) {
            availabilityRecord->timedMessageId = 0xafe4;
            break;
        }
        typeCheckIndex = 0;
        messageImageIds = buf + 2;
        goto c1;
    b1:
        if (MenuWidget_IsTypeFourMessageImage(messageImageIds[typeCheckIndex]) != 0) {
            availabilityRecord->timedMessageId = 0xafe2;
            availabilityRecord->choiceEnabled = 1;
            goto e1;
        }
        typeCheckIndex++;
    c1:
        if (typeCheckIndex < messageImageCount) goto b1;
    e1:
        if (availabilityRecord->choiceEnabled == 0) {
            flagCheckIndex = 0;
            goto c2;
        b2:
            flagCheckIds = buf + 2;
            if (MenuWidget_IsMessageImageFlagSet(flagCheckIds[flagCheckIndex]) == 0) {
                availabilityRecord->timedMessageId = 0xaff5;
                availabilityRecord->choiceEnabled = 1;
                goto e2;
            }
            flagCheckIndex++;
        c2:
            if (flagCheckIndex < messageImageCount) goto b2;
        e2:
            if (availabilityRecord->choiceEnabled == 0) {
                availabilityRecord->timedMessageId = 0xafe3;
                availabilityRecord->choiceEnabled = 1;
            }
        }
        break;
    }
    return 1;
}
