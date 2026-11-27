#include "types.h"
typedef struct N { struct N *next; u8 p0[0xc]; u32 f10; u32 f14; u32 f18; u32 f1c; u32 f20; } N;
extern N **Battle_GetCurrentAiActionList(void);
extern s32 Unit_GetProperty(u32 a, s32 b);
static inline BOOL chk(u32 p) { return (Unit_GetProperty(p, 8) & 4) != 0; }
void Battle_SetFilteredAiCandidateFootprintRejection(void *a, s32 mode, s32 on)
{
    N *n;
    if (mode != 1) return;
    n = *Battle_GetCurrentAiActionList();
    goto c;
b:
    if (chk(n->f10)) {
        if (on != 0) n->f20 |= 2;
        else n->f20 &= ~2;
    }
    n = n->next;
c:
    if (n != 0) goto b;
}
