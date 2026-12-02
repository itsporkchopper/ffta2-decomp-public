#include "types.h"

typedef struct {
    u8 pad0[0x88];
    u8 x88[0x1d8 - 0x88];
    void (*updateCallback)(void *);
    void (*cleanupCallback)(void *);
    u8 pad1e0[0x218 - 0x1e0];
    u8 *p218;
    s32 pad0f : 19;
    s32 f19 : 1;
} PartyMenuBankedPanelAccess;

extern void PartyMenu_InitConfiguredWindow(void *, void *);
extern s32 PartyMenu_FreeWindowStorage(void *);
extern void UiObj_SetDrawPriority(void *, s32);
extern s32 Stub_ReturnZero(void *object, s32 value);
extern void HitRects_SetEnabled(void *, s32);
extern void HitRects_Register(void *);
extern void HitRects_Unregister(void *);

s32 PartyMenu_HandleBankedPanelMessage(PartyMenuBankedPanelAccess *self, s32 *msg) {
    switch (msg[0]) {
    case 1:
        PartyMenu_InitConfiguredWindow(self, msg);
        UiObj_SetDrawPriority(self, 0x65);
        break;
    case 3:
        if (self->updateCallback != 0) {
            self->updateCallback(self);
        }
        break;
    case 5:
        if (self->f19) {
            u8 *bankHitRectBase = self->p218;
            HitRects_SetEnabled(self->x88, 1);
            HitRects_Register(bankHitRectBase + 0x40);
        }
        break;
    case 4:
        if (self->f19) {
            u8 *bankHitRectBase = self->p218;
            HitRects_SetEnabled(self->x88, 0);
            HitRects_Unregister(bankHitRectBase + 0x40);
        }
        break;
    case 2:
    case 6:
        if (self->cleanupCallback != 0) {
            self->cleanupCallback(self);
        }
        PartyMenu_FreeWindowStorage(self);
        break;
    default:
        return Stub_ReturnZero(self, 0);
    }
    return 0;
}
