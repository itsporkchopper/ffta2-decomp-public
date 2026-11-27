#include "types.h"
extern void TextObject_Destroy(void *n);
void TextObject_DestroyThunk(void *n)
{
    TextObject_Destroy(n);
}
