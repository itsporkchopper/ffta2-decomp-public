#include "types.h"

extern void EfxCommand_GetEntryBody(void *, void *);
extern void EfxCommand_GetKindOneEntryBody(void *, void *);
extern void EfxCommand_GetKindTwoEntryBody(void *, void *);

void EfxCommand_GetEntryBodyByKind(u8 *p, void *q)
{
    switch (p[1]) {
    case 0:
        EfxCommand_GetEntryBody(p, q);
        return;
    case 1:
        EfxCommand_GetKindOneEntryBody(p, q);
        return;
    case 2:
        EfxCommand_GetKindTwoEntryBody(p, q);
        return;
    }
}
