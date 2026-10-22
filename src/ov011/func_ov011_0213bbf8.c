#include "types.h"

typedef struct {
    u32 w0;
    u16 h4;
} Rec;

typedef struct {
    u8 b0;
    u8 b1;
    u8 b2;
} Ent;

extern Ent *func_020cb494(u32);

s32 func_ov011_0213bbf8(Rec *a, Rec *b) {
    Ent *ea = func_020cb494(a->h4);
    Ent *eb = func_020cb494(b->h4);
    s32 d = ea->b2 - eb->b2;
    if (d == 0) {
        d = a->h4 - b->h4;
    }
    return d;
}
