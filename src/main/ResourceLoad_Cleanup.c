#include "types.h"
extern void UiResource_FreeLoadedData(u32);
extern void ResourceLoad_RequestDestroy(u32);
extern void UiTexture_Release(u32);
extern void MsgGroup_Unload(u32);
extern void SystemData_FreeTable(u32);
extern void EventScript_ReleaseChoiceFaceTexture(void);
extern void Mem_Free(u32);
extern void SndPlayer_UnloadArchive(u32);
extern void Sound_UnloadCommonBanks(u32);
extern void ItemIcon_UnloadSlot(u32);
extern void UnitActor_ReleaseAndRemoveUnit(u32);
extern void ResourceLoad_ReleaseEntryDataPair(void);
extern u32 gResourceLoadSharedPayloadBuffersStorage[];

typedef struct { u8 type; u8 state; u8 b2; u8 b3; u32 f4; u32 f8; u32 fc; } ResourceLoadEntry;
typedef struct { u32 f0 : 1; s32 f1 : 1; s32 f2 : 1; u32 r : 29; } F;
typedef struct {
    u8 pad0[0x80]; F f80; u8 completed; u8 entryCount; u8 pad1[0xe]; ResourceLoadEntry entries[1];
} ResourceLoadCleanupView;

#pragma opt_strength_reduction off
void ResourceLoad_Cleanup(ResourceLoadCleanupView *group) {
    ResourceLoadEntry *entry;
    s32 i;
    if (group == 0) return;
    if (group->f80.f2) return;
    if (group->f80.f1) return;
    i = 0;
    goto cond;
body:
    {
        entry = group->entries + i;
        if (entry->state != 3) {
            entry->f8 = 0;
            goto next;
        }
        switch (entry->type) {
        case 0:
            UiResource_FreeLoadedData(entry->f8);
            break;
        case 1:
            UiResource_FreeLoadedData(entry->f8);
            if (entry->fc != 0) {
                ResourceLoad_RequestDestroy(entry->fc);
                entry->fc = 0;
            }
            break;
        case 2:
            UiTexture_Release(entry->f8);
            break;
        case 3:
            MsgGroup_Unload(entry->f4);
            break;
        case 4:
            SystemData_FreeTable(entry->f4);
            break;
        case 5:
            EventScript_ReleaseChoiceFaceTexture();
            break;
        case 6: {
            u32 k = (u16)entry->f4;
            if (k < 3) {
                Mem_Free(gResourceLoadSharedPayloadBuffersStorage[k]);
                gResourceLoadSharedPayloadBuffersStorage[k] = 0;
            } else {
                Mem_Free(entry->f8);
            }
            break;
        }
        case 7:
            Mem_Free(entry->f8);
            break;
        case 8:
            SndPlayer_UnloadArchive(entry->f8);
            break;
        case 9:
            Sound_UnloadCommonBanks(entry->f4);
            break;
        case 10: {
            u32 v = entry->f4;
            u32 hi = (u16)(v >> 16);
            u32 lo = (u16)v;
            switch (lo) {
            case 0: ItemIcon_UnloadSlot(hi); break;
            case 1: ItemIcon_UnloadSlot(3); break;
            }
            break;
        }
        case 11:
            UiTexture_Release(entry->f8);
            break;
        case 12:
            UnitActor_ReleaseAndRemoveUnit(entry->f8);
            break;
        case 13:
            ResourceLoad_ReleaseEntryDataPair();
            break;
        default:
            break;
        }
        entry->f8 = 0;
    }
next:
    i++;
cond:
    if (i < group->entryCount) goto body;
    group->f80.f2 = 1;
}
