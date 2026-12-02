#include "party_menu.h"

typedef struct {
    u16 h0;
    u8 b2;
    s8 b3;
    u8 f0 : 1;
    u8 f1 : 1;
    u8 pad4 : 6;
    u8 b5;
} Pkt;

extern s32 HelpWindow_IsClosed(void);
extern s32 HelpWindow_IsReady(void);
extern void HelpWindow_RequestClose(void);
extern void MI_CpuFill8(void *, s32, s32);
extern s32 PartyMenu_GetEntryMode(void);
extern void HelpWindow_SetMessageWindowFlagNine(s32);
extern void HelpWindow_CreateFromRequest(Pkt *);
extern void HelpWindow_UpdateFromRequest(Pkt *);
extern void Sound_PlayMenuEffect(s32);
extern u16 PartyMenu_ResolveHelpContentKey(PartyMenuContext *, s32, u32);

static inline void build(Pkt *helpRequest, u16 helpContentKey) {
    MI_CpuFill8(helpRequest, 0, 6);
    helpRequest->b3 = -16;
    if (helpContentKey >= 0x9858 && helpContentKey < 0x9858 + 1000) {
        helpRequest->h0 = helpContentKey - 0x9858;
        helpRequest->f1 = 1;
    } else {
        helpRequest->h0 = helpContentKey;
        helpRequest->f0 = 1;
    }
}

s32 PartyMenu_ProcessHelpWindowRequest(PartyMenuContext *self, s32 selectionCode, u32 b, s32 c, s32 d) {
    u16 helpContentKey;
    Pkt helpRequest;
    if (HelpWindow_IsClosed()) {
        if (c != 0 || d != 0) {
            helpContentKey = PartyMenu_ResolveHelpContentKey(self, selectionCode, b);
            if (helpContentKey == 0xffff) {
                Sound_PlayMenuEffect(10);
            } else {
                build(&helpRequest, helpContentKey);
                if (PartyMenu_GetEntryMode() == 3) {
                    HelpWindow_SetMessageWindowFlagNine(0);
                } else {
                    HelpWindow_SetMessageWindowFlagNine(1);
                }
                HelpWindow_CreateFromRequest(&helpRequest);
                self->shownHelpContentKey = helpContentKey;
                return 3;
            }
        }
    } else if (HelpWindow_IsReady()) {
        if (c != 0 && d == 0) {
            HelpWindow_RequestClose();
            return 6;
        }
        helpContentKey = PartyMenu_ResolveHelpContentKey(self, selectionCode, b);
        if (self->shownHelpContentKey != helpContentKey && helpContentKey != 0xffff) {
            build(&helpRequest, helpContentKey);
            HelpWindow_UpdateFromRequest(&helpRequest);
            self->shownHelpContentKey = helpContentKey;
        }
        return 3;
    }
    return 0;
}
