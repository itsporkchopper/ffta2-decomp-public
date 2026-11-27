#include "types.h"
extern void Obj_DestroyById(void *);
void MenuGraphics_DestroyUpperSubDisplayTextIfValid(s32 *p)
{
    if (p == 0 || *p == -1) {
        return;
    }
    Obj_DestroyById(p);
}
