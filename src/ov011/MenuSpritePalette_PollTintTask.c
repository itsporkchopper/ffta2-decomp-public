#include "types.h"

typedef struct {
    u8 pad0[0x6c];
    void *p;
    u8 pad70[0x61c - 0x70];
    u32 w61c;
} G;

extern G *gPartyMenu;
extern s32 MenuSpritePalette_PollTint(void *);
extern void Task_Kill(void *);

void MenuSpritePalette_PollTintTask(void *a) {
    G *g = gPartyMenu;
    if (MenuSpritePalette_PollTint(g->p) == 0) return;
    Task_Kill(a);
    g->w61c = 0;
}
