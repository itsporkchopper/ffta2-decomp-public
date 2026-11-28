#include "types.h"
typedef struct { u32 f0, f4, f8, fc; } G;
extern G gMenuGraphicsControl;
void MenuTransition_SetCompletionHold(u32 completionHold)
{
    gMenuGraphicsControl.fc = completionHold;
}
