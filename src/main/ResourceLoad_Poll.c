#include "types.h"
extern void UiObj_RequestDestroy(void *);
extern s32 Battle_GetContext(void);
extern s32 UnitActor_AreAllQueuesEmpty(void *);
extern s32 MsgGroup_GetLoadState(u32);
extern s32 UiTexture_FindByName(u32);
extern s32 UiTexture_IsLoadRequestInactive(u32);
extern s32 SystemData_PollLoads(void);
extern s32 Sound_FinishCommonBankLoads(u32);
extern s32 ItemIcon_PollLoads(void);
extern s32 ResourceLoad_PollEntryDataPairLoads(void);
extern s32 UiResource_AreLoadsComplete(void);
extern s32 FileEntry_IsDone(u32);
extern void FileEntry_Close(u32);
extern s32 SndPlayer_FinishArchiveLoad(u32);
extern u32 ItemIcon_CreateTextureStrip(void *, u32, s32);
extern void ItemIcon_UnloadSlot(s32);
extern void UiObj_CallHandler(u32, void *);
extern u8 gResourceLoadReadyMessageTemplate[];
extern u8 gItemIconTextureNameStorage[];
extern u32 gResourceLoadBufferLoadingMask[];

typedef struct { u32 messageId, payload, c; } UiReadyMessage;
typedef struct { u8 type; u8 state; u8 b2; u8 g0 : 1; u8 g1 : 1; u8 g2 : 6; u32 f4; u32 f8; u32 fc; } ResourceLoadEntry;
typedef struct { s32 f0 : 1; u32 r : 31; } F;
typedef struct {
    u8 pad0[0x78]; u32 f78; u32 receiver; F f80; u8 completed; u8 entryCount; u8 pad1[2]; u32 payload; u32 f8c; u32 f90; ResourceLoadEntry entries[1];
} ResourceLoadGroupView;

#pragma opt_lifetimes off
#pragma opt_strength_reduction off
#pragma opt_propagation off
void ResourceLoad_Poll(ResourceLoadGroupView *group) {
    UiReadyMessage message = *(UiReadyMessage *)gResourceLoadReadyMessageTemplate;
    ResourceLoadEntry *entries;
    ResourceLoadEntry *entry;
    ResourceLoadEntry *scanEntries;
    s32 i;
    if (group->completed == 1) {
        if (group->f80.f0 == 0) return;
        UiObj_RequestDestroy(group);
        if (group != 0) group->f78 |= 0x80;
        group->f80.f0 = 0;
        return;
    }
    if (group->f8c & 0x1000) {
        s32 t;
        if (Battle_GetContext() == 0) t = 1;
        else t = UnitActor_AreAllQueuesEmpty((u8 *)Battle_GetContext() + 0x1b8 + 0x9c00);
        if (t != 0) {
            group->f90 |= 0x1000;
            group->f8c &= ~0x1000;
        }
    }
    entries = group->entries;
    i = 0;
    goto cond1;
body1:
    {
        entry = entries + i;
        switch (entry->state) {
        case 1:
            switch (entry->type) {
            case 3:
                if (MsgGroup_GetLoadState(entry->f4) == 2) entry->state = 0;
                break;
            case 0: case 1:
                entry->state = 0;
                break;
            case 2:
                if (UiTexture_FindByName(entry->f4) == 0) {
                    entry->state = 4;
                } else if (UiTexture_IsLoadRequestInactive(entry->f8) != 0) {
                    entry->state = 0;
                }
                break;
            case 4:
                if (SystemData_PollLoads() != 0) entry->state = 0;
                break;
            case 5:
                entry->state = 0;
                break;
            case 6:
                if ((gResourceLoadBufferLoadingMask[0] & (1 << (u16)entry->f4)) == 0) entry->state = 0;
                break;
            case 9:
                if (Sound_FinishCommonBankLoads(entry->f4) != 0) entry->state = 0;
                break;
            case 10:
                if (ItemIcon_PollLoads() != 0) entry->state = 0;
                break;
            case 13:
                if (ResourceLoad_PollEntryDataPairLoads() != 0) entry->state = 0;
                break;
            default:
                break;
            }
            break;
        case 2:
            switch (entry->type) {
            case 3:
                if (MsgGroup_GetLoadState(entry->f4) == 2) entry->state = 3;
                break;
            case 4:
                if (SystemData_PollLoads() != 0) entry->state = 3;
                break;
            case 5:
                if (UiResource_AreLoadsComplete() != 0) entry->state = 3;
                break;
            case 6:
                if (FileEntry_IsDone(entry->fc) != 0) {
                    u32 idx = (u16)entry->f4;
                    FileEntry_Close(entry->fc);
                    entry->fc = 0;
                    entry->state = 3;
                    if (idx < 3) gResourceLoadBufferLoadingMask[0] &= ~(1 << idx);
                }
                break;
            case 7:
                if (FileEntry_IsDone(entry->fc) != 0) {
                    FileEntry_Close(entry->fc);
                    entry->fc = 0;
                    entry->state = 3;
                }
                break;
            case 8:
                if (SndPlayer_FinishArchiveLoad(entry->f8) != 0) entry->state = 3;
                break;
            case 9:
                if (Sound_FinishCommonBankLoads(entry->f4) != 0) entry->state = 3;
                break;
            case 10:
                if (ItemIcon_PollLoads() != 0) entry->state = 3;
                break;
            case 11:
                if (entry->g1) {
                    if (ItemIcon_PollLoads() != 0) {
                        entry->f8 = ItemIcon_CreateTextureStrip(gItemIconTextureNameStorage, (u16)entry->f4, 3);
                        entry->g1 = 0;
                    }
                } else if (UiTexture_IsLoadRequestInactive(entry->f8) != 0) {
                    if (entry->g0) ItemIcon_UnloadSlot(3);
                    entry->state = 3;
                }
                break;
            case 12:
                if (group->f90 & 0x1000) entry->state = 3;
                break;
            case 13:
                if (ResourceLoad_PollEntryDataPairLoads() != 0) entry->state = 3;
                break;
            default:
                break;
            }
            break;
        case 0: case 3: case 4:
        default:
            break;
        }
    }
    i++;
cond1:
    if (i < group->entryCount) goto body1;
    i = 0;
    goto cond2;
body2:
    {
        u8 s;
        scanEntries = group->entries;
        s = scanEntries[i].state;
        if (s != 0 && s != 3 && s != 4) goto out2;
        i++;
    }
cond2:
    if (i < group->entryCount) goto body2;
out2:
    if (i < group->entryCount) return;
    message.payload = group->payload;
    UiObj_CallHandler(group->receiver, &message);
    group->completed = 1;
}
