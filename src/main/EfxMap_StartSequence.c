#include "types.h"

typedef struct {
    u8 pad0[0x1ec];
    u8 f1ec;
    u8 playbackState;
    u8 pad1ee[4];
    u16 sequenceSelectorTag : 4;
    u16 mid : 4;
    u16 b8 : 1;
} EfxMapSequenceStartInstanceView;

typedef struct {
    u32 handle;
    u32 resourceId;
    u32 resourceGroupAddress;
    EfxMapSequenceStartInstanceView *instance;
    u8 pad10[8];
    s8 entryState;
    u8 pad19[3];
} EfxMapSequenceStartEntryView;

extern EfxMapSequenceStartEntryView gEfxMapHandleEntries[8];
extern void Efx_SetTextureResourceHeapId(u32);
extern void Mem_SetAllocMode(u32);
extern void Efx_ResetTextureResourceHeapSelection(void);
extern void Mem_ResetAllocMode(void);
extern s32 Efx_StartInstanceSequence(EfxMapSequenceStartInstanceView *, s32);

#pragma opt_strength_reduction off
s32 EfxMap_StartSequence(u32 handle, s32 sequenceSelector)
{
    s32 entryIndex;
    EfxMapSequenceStartEntryView *entry;

    if (sequenceSelector <= 0) return 0;
    if (sequenceSelector >= 11) return 0;
    entryIndex = 0;
    goto c;
b:
    entry = &gEfxMapHandleEntries[entryIndex];
    if (entry->handle == 0) return 0;
    if (entry->handle == handle) {
        if (entry->instance == 0) return 0;
        Efx_SetTextureResourceHeapId(2);
        Mem_SetAllocMode(4);
        if (Efx_StartInstanceSequence(entry->instance, sequenceSelector) == 0) {
            Efx_ResetTextureResourceHeapSelection();
            Mem_ResetAllocMode();
            return 0;
        }
        entry->instance->sequenceSelectorTag = sequenceSelector;
        Efx_ResetTextureResourceHeapSelection();
        Mem_ResetAllocMode();
        return 1;
    }
    entryIndex++;
c:
    if (entryIndex < 8) goto b;
    return 0;
}
