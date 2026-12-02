#include "types.h"

extern s32 UiResource_GetTextureNameCount(void *resourceData);
extern s32 UiResource_GetTextureNameEntry(void *resourceData, s32 i);

s32 UiResource_CopyTextureNamePointers(void *resourceData, s32 *out, s32 max)
{
    s32 n;
    s32 i;
    if (resourceData == 0) {
        return 0;
    }
    n = UiResource_GetTextureNameCount(resourceData);
    if (out != 0) {
        i = 0;
        goto cond;
    body:
        if (i >= max) {
            goto end;
        }
        out[i] = UiResource_GetTextureNameEntry(resourceData, i) + 1;
        i++;
    cond:
        if (i < n) {
            goto body;
        }
    }
end:
    return n;
}
