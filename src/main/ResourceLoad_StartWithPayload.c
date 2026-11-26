#include "types.h"
#pragma opt_lifetimes off
#pragma opt_propagation off

typedef struct ResourceLoadDescriptor { u8 type; u8 pad[3]; u32 p; } ResourceLoadDescriptor;
typedef struct UiLoadMessage { u32 messageId; u32 w1; u32 w2; } UiLoadMessage;
typedef struct ResourceLoadStartInfo { u8 descriptorCount; u8 pad[3]; ResourceLoadDescriptor *descriptors; u32 receiver; u32 payload; } ResourceLoadStartInfo;

extern const UiLoadMessage gResourceLoadStartMessageTemplate;
extern u32 UiResource_GetTextureNameCount(u32 p);
extern u32 UiTexture_FindByName(u32 p);
extern u32 UiTexture_IsLoadRequestInactive();
extern u32 MsgGroup_GetLoadState(u32 p);
extern u32 Sound_HasCommonBank(u32 p);
extern s32 UiResource_CopyTextureNamePointers(u32 p, u32 *buf, u32 n);
extern void UiObj_CallHandler(u32 cb, UiLoadMessage *l);
extern u32 UiObj_Create(u32 a, u32 sz, void *fn, UiLoadMessage *l);
extern void ResourceLoad_HandleMessage();

u32 ResourceLoad_StartWithPayload(ResourceLoadDescriptor *descriptors, s32 n, u32 receiver, u32 payload)
{
    u32 textureNames[20];
    ResourceLoadStartInfo startInfo;
    UiLoadMessage message;
    s32 needsLoading;
    s32 i;
    s32 j;
    u8 expandedCount;
    s32 textureCount;
    message = gResourceLoadStartMessageTemplate;
    message.w1 = payload;
    if (descriptors == 0 || n == 0) {
        if (receiver != 0) UiObj_CallHandler(receiver, &message);
        return 0;
    }
    i = expandedCount = 0;
    goto c1;
b1:
    switch (descriptors[i].type) { case 0xf: expandedCount = expandedCount + UiResource_GetTextureNameCount(descriptors[i].p); break; default: expandedCount = expandedCount + 1; }
    i++;
c1:
    if (i < n) goto b1;
    needsLoading = i = 0;
    goto c2;
b2:
    switch (descriptors[i].type) {
    case 2:
        if (UiTexture_FindByName(descriptors[i].p) == 0) goto fail;
        switch (UiTexture_IsLoadRequestInactive()) { case 0: goto fail; }
        goto next;
    case 3: {
        u32 groupLoadState = MsgGroup_GetLoadState(descriptors[i].p);
        if (groupLoadState == 0 || groupLoadState == 1) goto fail;
        switch (groupLoadState) { case 2: goto next; }
        goto fail;
    }
    case 9:
        switch (Sound_HasCommonBank(descriptors[i].p)) { case 0: goto fail; }
        goto next;
    case 15:
        textureCount = UiResource_CopyTextureNamePointers(descriptors[i].p, textureNames, 0x14);
        j = 0;
        goto jc;
    jb:
        if (UiTexture_FindByName(textureNames[j]) == 0) goto jd;
        if (UiTexture_IsLoadRequestInactive() == 0) goto jd;
        j++;
    jc:
        if (j < textureCount) goto jb;
    jd:
        if (j == textureCount) goto next;
        goto fail;
    case 16:
        goto next;
    case 0: case 1: case 4: case 5: case 6: case 7: case 8: case 10: case 11: case 12: case 13: case 14:
    default:
        goto fail;
    }
fail:
    needsLoading = 1;
    goto done;
next:
    i++;
c2:
    if (i < n) goto b2;
done:
    if (needsLoading == 0) {
        if (receiver != 0) UiObj_CallHandler(receiver, &message);
        return 0;
    }
    startInfo.descriptorCount = n;
    startInfo.descriptors = descriptors;
    startInfo.receiver = receiver;
    startInfo.payload = payload;
    message.messageId = 1;
    message.w1 = (u32)&startInfo;
    {
        u32 objectSize = 0x94;
        return UiObj_Create(0, objectSize + expandedCount * 16, ResourceLoad_HandleMessage, &message);
    }
}
