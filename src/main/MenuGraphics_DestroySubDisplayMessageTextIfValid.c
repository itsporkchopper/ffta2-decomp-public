#include "types.h"
extern void Obj_DestroyById(void *);
void MenuGraphics_DestroySubDisplayMessageTextIfValid(s32 *p)
{
    if (p == 0 || *p == -1) {
        return;
    }
    Obj_DestroyById(p);
}
