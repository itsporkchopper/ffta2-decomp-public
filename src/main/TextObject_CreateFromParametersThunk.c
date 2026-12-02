#include "types.h"
extern void *TextObject_CreateFromParameters(void *parameters);
void *TextObject_CreateFromParametersThunk(void *parameters)
{
    return TextObject_CreateFromParameters(parameters);
}
