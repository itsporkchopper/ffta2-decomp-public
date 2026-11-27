#include "types.h"

typedef struct N { u32 f0; struct N *next; void *f8; } N;
extern struct { u32 pad[2]; N *head; } gMenuGraphicsIconAnimationIndexStorage;
extern void Task_Pause(void *p);
extern void Task_Resume(void *p);

void MenuGraphics_SetKeyedVisualTasksPaused(s32 a)
{
    N *n = gMenuGraphicsIconAnimationIndexStorage.head;
    goto cond;
body:
    if (a != 0 && n->f8 != 0) {
        Task_Pause(n->f8);
    } else if (a == 0 && n->f8 != 0) {
        Task_Resume(n->f8);
    }
    n = n->next;
cond:
    if (n != 0) goto body;
}
