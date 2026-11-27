#include "types.h"

extern void EfxCommand_GetEntryBody(void *, void *);
extern void func_02039200(void *, void *);
extern void func_020375dc(void *, void *);

void EfxCommand_GetEntryBodyByKind(u8 *p, void *q)
{
    switch (p[1]) {
    case 0:
        EfxCommand_GetEntryBody(p, q);
        return;
    case 1:
        func_02039200(p, q);
        return;
    case 2:
        func_020375dc(p, q);
        return;
    }
}
