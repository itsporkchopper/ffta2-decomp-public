#include "types.h"

typedef struct {
    u32 w0;
    u32 messageCode;
    u32 rowIndex;
} PartyMenuListMessageView;

typedef struct {
    u32 w0;
    u16 h4;
    u16 h6;
    u32 abilityGroupId : 16;
    u32 rest : 16;
} PartyMenuAbilityGroupRowView;

typedef struct {
    u8 pad0[0x620];
    s32 f0 : 1;
} Big;

typedef struct {
    u8 pad0[0x84];
    Big *context;
    u8 pad88[0x218 - 0x88];
    PartyMenuAbilityGroupRowView *rowStorage;
} PartyMenuWindowPrefixView;

extern void ItemInfo_SetAbilityCategory(u32);
extern void UiTextPanel_SetNormalBrightnessById(s32, s32);
extern s32 HelpWindow_IsClosed(void);
extern void PartyMenu_ProcessHelpWindowRequest(Big *, s32, u32, s32, s32);

void PartyMenu_UpdateAbilityGroupAndHelp(PartyMenuWindowPrefixView *self, PartyMenuListMessageView *msg) {
    u32 abilityGroupId = (u16)(u16)self->rowStorage[msg->rowIndex].abilityGroupId;
    s32 requestHelp = 1;
    ItemInfo_SetAbilityCategory(abilityGroupId);
    UiTextPanel_SetNormalBrightnessById(0x24, abilityGroupId != 0 ? requestHelp : 0);
    if (msg->messageCode != 0x8003) {
        requestHelp = 0;
    }
    if (self->context->f0) {
        if (HelpWindow_IsClosed() != 0) {
            requestHelp = 1;
        }
    }
    PartyMenu_ProcessHelpWindowRequest(self->context, 0x11, abilityGroupId, requestHelp, 0);
}
