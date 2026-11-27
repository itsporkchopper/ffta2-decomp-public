#include "types.h"

typedef struct N { u32 f0; struct N *next; u32 f8; u32 key; u32 f10; u32 f14; s32 f18; u8 pad[0x9c]; u8 f0b : 1; u8 f1b : 1; } N;
extern struct { u32 pad[2]; N *head; } gMenuGraphicsIconAnimationIndexStorage;
extern s32 MenuGraphics_AreKeyedVisualPhaseCurvesComplete(void *n);
extern void MenuGraphics_RequestKeyedVisualRemoval(void *n);

BOOL MenuGraphics_PollKeyedVisualPhaseComplete(u32 a)
{
    N *n = gMenuGraphicsIconAnimationIndexStorage.head;
    goto cond;
body:
    if (a == n->key) {
        if (n->f1b == 0) return 0;
        if (MenuGraphics_AreKeyedVisualPhaseCurvesComplete(n) != 0) {
        switch (n->f18) {
        case 0:
            n->f18 = 1;
            n->f14 = 0;
            break;
        case 1:
            break;
        case 2:
            MenuGraphics_RequestKeyedVisualRemoval(n);
            break;
        default:
            break;
        }
        return 1;
        }
        return 0;
    }
    n = n->next;
cond:
    if (n != 0) goto body;
    return 1;
}
