#include "types.h"
extern u32 gTextInlineGraphicsAndWindowResumeStorage;
u32 Text_GetWindowResumeRequest(void)
{
    return gTextInlineGraphicsAndWindowResumeStorage;
}
