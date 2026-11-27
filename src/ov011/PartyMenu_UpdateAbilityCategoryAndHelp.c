#include "types.h"

typedef struct {
    u8 pad0[0x5ec];
    u16 viewCode;
    u8 pad5ee[0x620 - 0x5ee];
    s32 f0 : 1;
} PartyMenuAbilityHelpContextAccess;

typedef struct {
    u8 pad0[0x8c];
    u16 h8c;
    u16 abilityCategory;
} PartyMenuAbilityCategoryEntryAccess;

typedef struct {
    u8 pad0[0x9e];
    s16 h9e;
    s16 ha0;
    s16 ha2;
    s16 ha4;
    s16 ha6;
    s16 ha8;
} PartyMenuAbilityCategoryListAccess;

typedef struct {
    u8 pad0[0x7c];
    PartyMenuAbilityCategoryListAccess *listChild;
    u8 pad80[0x84 - 0x80];
    PartyMenuAbilityHelpContextAccess *context;
    u8 pad88[0x218 - 0x88];
    u8 *rowStorage;
} PartyMenuAbilityCategoryWindowAccess;

extern void ItemInfo_SetAbilityCategory(u16);
extern void UiTextPanel_SetNormalBrightnessById(s32, s32);
extern s32 HelpWindow_IsClosed(void);
extern s32 PartyMenu_ProcessHelpWindowRequest(void *, u16, s32, s32, s32);

s32 PartyMenu_UpdateAbilityCategoryAndHelp(PartyMenuAbilityCategoryWindowAccess *self, u32 *msg) {
    s32 rowIndex;
    PartyMenuAbilityCategoryEntryAccess *categoryEntry;
    u16 abilityCategory;
    s32 helpRequestGate;
    if (self->listChild == 0) {
        rowIndex = 0;
    } else {
        rowIndex = self->listChild->ha8 + self->listChild->ha2 + self->listChild->h9e * (self->listChild->ha6 + self->listChild->ha4);
    }
    categoryEntry = (PartyMenuAbilityCategoryEntryAccess *)(self->rowStorage + rowIndex * 0x94);
    abilityCategory = categoryEntry->abilityCategory;
    helpRequestGate = 1;
    ItemInfo_SetAbilityCategory(abilityCategory);
    if (self->context->viewCode == 5) {
        s32 normalBrightness = helpRequestGate;
        if (categoryEntry->h8c == 0) {
            normalBrightness = 0;
        }
        if (abilityCategory == 0x60 || abilityCategory == 0x62) {
            normalBrightness = 0;
        }
        UiTextPanel_SetNormalBrightnessById(0x22, normalBrightness);
    }
    if (msg[1] != 0x8003) {
        helpRequestGate = 0;
    }
    if (self->context->f0) {
        if (HelpWindow_IsClosed() != 0) {
            helpRequestGate = 1;
        }
    }
    return PartyMenu_ProcessHelpWindowRequest(self->context, abilityCategory, 0, helpRequestGate, 0);
}
