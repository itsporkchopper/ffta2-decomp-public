#include "types.h"
typedef struct {
    u8 pad0[0x7c];
    u8 state;
    u8 pad7d[0x1f];
    void *f9c;
} O;
extern s32 UiWindow_QueryRequestLifecycleCode(void *);
s32 MenuWidget_IsTimedMessageHostOpen(O *o)
{
    s32 r;
    if (o == 0) return 0;
    if (o->state != 0) return 0;
    if (o->f9c == 0) return 0;
    r = UiWindow_QueryRequestLifecycleCode(o->f9c);
    switch (r) { case 3: case 4: return 1; default: return 0; }
}
