#include "types.h"

typedef struct Fl { s32 f0 : 1; s32 f1 : 1; s32 f2 : 1; s32 f3 : 1; } Fl;
extern BOOL MenuWidget_IsGridScrollInProgress(u8 *p);

BOOL MenuWidget_CanProcessGridInput(u8 *p)
{
    Fl *a;
    Fl *b;
    if (p == 0) {
        return 0;
    }
    a = (Fl *)(p + 0x80);
    if (a->f0 == 0) {
        return 0;
    }
    if (a->f1) {
        return 0;
    }
    if (a->f2) {
        return 0;
    }
    b = (Fl *)(p + 0x72c);
    if (b->f1) {
        return 0;
    }
    if (b->f3) {
        return 0;
    }
    if (b->f0) {
        return 0;
    }
    if (MenuWidget_IsGridScrollInProgress(p)) {
        return 0;
    }
    if (p[0x85]) {
        return 0;
    }
    return *(u32 *)(p + 0x728) == 0;
}
