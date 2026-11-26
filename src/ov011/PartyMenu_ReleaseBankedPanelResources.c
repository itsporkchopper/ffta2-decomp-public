#include "types.h"

typedef struct {
    void *textElements[4];
    u8 pad[0x50 - 0x10];
    s32 resourceHandle;
} PartyMenuBankedPanelResourceAccess;

typedef struct { u8 pad[0x218]; PartyMenuBankedPanelResourceAccess *panelStorage; } PartyMenuBankedPanelWindowAccess;

extern void Heap_FreeById(u32, void *);
extern void UiText_Clear(void *);

s32 PartyMenu_ReleaseBankedPanelResources(PartyMenuBankedPanelWindowAccess *window)
{
    PartyMenuBankedPanelResourceAccess *panelStorage = window->panelStorage;
    s32 i;
    if (panelStorage == 0) {
        return 0;
    }
    if (panelStorage->resourceHandle != -1) {
        Heap_FreeById(1, &panelStorage->resourceHandle);
        panelStorage->resourceHandle = -1;
    }
    i = 0;
    goto cond;
body:
    if (panelStorage->textElements[i] != 0) {
        UiText_Clear(panelStorage->textElements[i]);
    }
    i++;
cond:
    if (i < 4) goto body;
    return 0;
}
