#include "types.h"

extern void (*ARM9_CTOR_START[])(void);

void __call_static_initializers(void)
{
    void (**constructorCursor)(void) = ARM9_CTOR_START;

    while (constructorCursor != 0 && *constructorCursor != 0) {
        (*constructorCursor)();
        constructorCursor++;
    }
}
