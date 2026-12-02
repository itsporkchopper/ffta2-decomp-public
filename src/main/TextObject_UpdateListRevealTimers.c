#include "types.h"

typedef struct {
    u8 pad0[0x270];
    u32 b0 : 1;
    u32 b1 : 1;
    u32 b2 : 1;
    u32 b3 : 1;
} Q;

typedef struct N {
    u8 pad0[4];
    struct N *next;
    u8 pad8[0x20 - 8];
    u8 f20_0 : 1;
    u8 pad21[0x120 - 0x21];
    Q *q;
} N;

extern N *gTextObjectLists;
extern void TextObject_UpdateRevealTimers(N *n, s32 advanceTimers);

void TextObject_UpdateListRevealTimers(void)
{
    N *n = gTextObjectLists;
    s32 z = 0;
    s32 advanceTimers;
    goto cond;
body:
    if (n->f20_0 == 1) {
        advanceTimers = 1;
        if (n->q != 0) {
            if (n->q->b1 == 0 || n->q->b3 != 0) {
                advanceTimers = z;
            }
        }
        TextObject_UpdateRevealTimers(n, advanceTimers);
    }
    n = n->next;
cond:
    if (n != 0) goto body;
}
