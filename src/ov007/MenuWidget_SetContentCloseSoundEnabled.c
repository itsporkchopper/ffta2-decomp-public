#include "types.h"

typedef struct {
    u8 pad[0x2ec];
    u32 a : 3;
    u32 b : 1;
} S;

void MenuWidget_SetContentCloseSoundEnabled(S *s, int v)
{
    if (s == 0) {
        return;
    }
    s->b = (v == 0);
}
