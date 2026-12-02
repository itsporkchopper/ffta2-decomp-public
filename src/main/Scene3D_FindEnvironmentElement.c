#include "types.h"
typedef struct { u8 id; u8 p[0x2b]; } EnvironmentTextureElement;
typedef struct { u8 p0[0x3a]; u8 elementCount; u8 p1[0x39]; EnvironmentTextureElement *elements; } EnvironmentContextView;

EnvironmentTextureElement *Scene3D_FindEnvironmentElement(EnvironmentContextView *environmentContext, u32 elementId)
{
    s32 i;
    EnvironmentTextureElement *element;
    i = 0;
    element = environmentContext->elements;
    goto c;
b:
    if (element->id == elementId) { return element; }
    i++;
    element++;
c:
    if (i < ((volatile EnvironmentContextView *)environmentContext)->elementCount) goto b;
    return 0;
}
