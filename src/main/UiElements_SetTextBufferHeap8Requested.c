#include "types.h"

typedef struct {
    u8 pad[0x1c];
    u32 pad0 : 3;
    u32 flag : 1;
    u32 rest : 28;
} S;

void UiElements_SetTextBufferHeap8Requested(S *s, s32 v)
{
    u32 x;
    if (v != 0) {
        x = 1;
    } else {
        x = 0;
    }
    s->flag = x;
}
