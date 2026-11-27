#include "types.h"
typedef struct { u32 f0, f4, f8, fc, f10, f14; } G;
extern G gMenuGraphicsSubScreenMenuControl;
extern char gMenuGraphicsSubScreenHeadingTextObjectId[], gMenuGraphicsSubScreenVariableMessageTextObjectId[], gMenuGraphicsSubScreenCombinedMessageTextObjectId[], gMenuGraphicsSubScreenEncodedValueTextObjectId[];
extern void Obj_DestroyById(void *);
void MenuGraphics_ClearSceneTaskTextObjects(void)
{
    gMenuGraphicsSubScreenMenuControl.f10 = 1;
    gMenuGraphicsSubScreenMenuControl.fc = 0;
    Obj_DestroyById(gMenuGraphicsSubScreenHeadingTextObjectId);
    Obj_DestroyById(gMenuGraphicsSubScreenVariableMessageTextObjectId);
    Obj_DestroyById(gMenuGraphicsSubScreenCombinedMessageTextObjectId);
    Obj_DestroyById(gMenuGraphicsSubScreenEncodedValueTextObjectId);
}
