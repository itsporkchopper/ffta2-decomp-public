#include "types.h"
typedef struct { u8 lo : 1; u8 hi : 7; u8 pad1; u16 pad2; u16 h4; } E;
typedef struct { u16 hdr; E e[1]; } Tab;
typedef struct {
    u8 pad0[0x7c];
    u8 state;
    u8 pad7d[7];
    u8 f84;
    u8 pad85[3];
    Tab *f88;
    void *f8c;
} O;
typedef struct { u8 a; u8 b; u16 c; } R;
extern s32 UiWindow_GetRequestChoiceIndex(void *);
s32 MenuWidget_TryReadPackedChoiceHostResult(O *o, R *r)
{
    if (o->state != 1) return 0;
    if (o->f84 != 0) {
        if (r != 0) {
            E *e = &o->f88->e[UiWindow_GetRequestChoiceIndex(o->f8c)];
            r->a = o->f84;
            r->b = e->hi;
            r->c = e->h4;
        }
        return 1;
    }
    return 0;
}
