#include "types.h"

typedef struct {
    u8 pad[0x80];
    u32 b0 : 1;
    u32 b1 : 1;
    s32 b2 : 1;
    s32 b3 : 1;
} S;
extern void UiSequence_RequestAdvance(u32 a);

void MenuWidget_RequestIndexedMessageHostClose(u8 *a)
{
    S *s = (S *)a;
    if (a == 0) {
        return;
    }
    if (s->b2) {
        return;
    }
    if (s->b3) {
        return;
    }
    if (a[0x7c] == 0) {
        a[0x87] = 0;
        if (*(u32 *)(a + 0xd0) != 0) {
            UiSequence_RequestAdvance(*(u32 *)(a + 0xd0));
        }
        if (*(u32 *)(a + 0xd4) != 0) {
            UiSequence_RequestAdvance(*(u32 *)(a + 0xd4));
        }
    }
    s->b0 = 0;
    s->b1 = 1;
    s->b2 = 1;
}
