#include "types.h"
extern void *TextObject_CreateFromParameters(void);
void *TextObject_CreateFromParametersThunk(void)
{
    return TextObject_CreateFromParameters();
}
