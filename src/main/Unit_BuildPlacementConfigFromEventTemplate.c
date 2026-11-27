#include "types.h"

typedef struct {
    u8 templateId, unitType, b2, growthAdvanceLimit;
    u16 rAbilityId, pAbilityId, nameMessageId, ha, hc, he, equipmentSlot0ItemId, equipmentSlot1ItemId, equipmentSlot2ItemId, equipmentSlot3ItemId, equipmentSlot4ItemId;
} UnitPlacementConfigPrefixView;
typedef struct {
    u8 templateId, unitType;
    u8 pad2[2];
    u16 nameMessageId, h6, h8;
    u8 pad[0x1a - 0xa];
    u8 b1a;
    u8 pad1b[0x24 - 0x1b];
    u16 rAbilityId, pAbilityId, equipmentSlot0ItemId, equipmentSlot1ItemId, equipmentSlot2ItemId, equipmentSlot3ItemId, equipmentSlot4ItemId;
} EventPlacementTemplatePrefixView;

extern s32 UnitData_GetProperty(s32 templateId, s32 unitType, s32 propertyId);

void Unit_BuildPlacementConfigFromEventTemplate(UnitPlacementConfigPrefixView *placementConfig, EventPlacementTemplatePrefixView *eventTemplate)
{
    u8 v;

    if (placementConfig == 0 || eventTemplate == 0) {
        return;
    }
    placementConfig->templateId = eventTemplate->templateId;
    placementConfig->unitType = eventTemplate->unitType;
    v = eventTemplate->b1a;
    if (UnitData_GetProperty(eventTemplate->templateId, eventTemplate->unitType, 0x8e) != 0) {
        if (eventTemplate->b1a == 0x56) {
            v = 0;
        }
    }
    placementConfig->b2 = v;
    placementConfig->rAbilityId = eventTemplate->rAbilityId;
    placementConfig->pAbilityId = eventTemplate->pAbilityId;
    placementConfig->equipmentSlot0ItemId = eventTemplate->equipmentSlot0ItemId;
    placementConfig->equipmentSlot1ItemId = eventTemplate->equipmentSlot1ItemId;
    placementConfig->equipmentSlot2ItemId = eventTemplate->equipmentSlot2ItemId;
    placementConfig->equipmentSlot3ItemId = eventTemplate->equipmentSlot3ItemId;
    placementConfig->equipmentSlot4ItemId = eventTemplate->equipmentSlot4ItemId;
    placementConfig->nameMessageId = eventTemplate->nameMessageId;
    placementConfig->ha = eventTemplate->h6;
    placementConfig->hc = eventTemplate->h8;
}
