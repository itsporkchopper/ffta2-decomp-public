#include "types.h"
extern u32 gTextInlineGraphicsAndWindowResumeStorage;
void Text_SetWindowResumeRequest(u32 windowResumeRequest)
{
    gTextInlineGraphicsAndWindowResumeStorage = windowResumeRequest;
}
